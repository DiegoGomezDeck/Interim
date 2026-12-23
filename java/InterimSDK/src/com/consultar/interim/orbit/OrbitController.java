package com.consultar.interim.orbit;

import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.cpu.SIOBoard;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class OrbitController implements SIOBoard {

   private static final int         BEHIND              = 020;
   private static final int         STABLE_ROS          = 040;
   private static final int         INCON               = 0100;
   private static final int         RESET               = 1;
   private static final int         CLRFRESH            = 2;
   private static final int         WHICH               = 4;
   private static final int         SET_GOAWAY          = 010;
   private static final int         CLR_BEHIND          = 020;
   private static final int         SLOTTAKE            = 0100;
   private static final int         ESS                 = 0200;
   private static final int         AUX_SHIFT           = 8;
   private static final int         STATUS_ADDRESSES    = 077;
   private static final int         PRINTERS            = 4;
   private static final int         SOFTWARE_BOOT       = 0100000;
   private static final int         DBC_SHIFT           = 12;
   private static final long        REFRESH_NANOSECONDS = 2000000;
   private static final Word16Field X                   = new Word16Field(12, 4);
   private static final Word16Field Y                   = new Word16Field(0, 12);
   private static final Word16Field MINUS_HEIGHT        = new Word16Field(0, 12);
   private static final Word16Field DBC                 = new Word16Field(12, 4);
   private static final Word16Field WIDTH               = new Word16Field(0, 12);

   private final Scheduler       _scheduler;
   private final PriorityEncoder _wakeups;
   private ROSInterface          _ros;
   private OrbitRefreshTimer     _refreshTimer;
   private OrbitEIP              _eip;
   private boolean               _run;
   private boolean               _refresh;
   private boolean               _iacs;
   private boolean               _goAway;
   private boolean               _slotTake;
   private int                   _statusAddress;
   private int                   _fa;
   private BandBuffer            _bufferA;
   private BandBuffer            _bufferB;
   private BandBuffer            _image;
   private BandBuffer            _output;
   private boolean               _incon;
   private boolean               _behind;
   private int                   _outputX;
   private int                   _outputWord;
   private short                 _rob;
   private short[]               _ink = new short[16];
   private int                   _x;
   private int                   _y;
   private int                   _height;
   private int                   _dbc;
   private int                   _width;
   private int                   _characterX;
   private int                   _characterY;
   private int                   _bitsMerged;

   private void connectEvents() {
      _refreshTimer.connect(this);
      _eip.connect(this);
   }

   private void resetOrbit() {
      _iacs       = false;
      _goAway     = false;
      _slotTake   = false;
      _fa         = 0;
      _image      = _bufferA;
      _output     = _bufferB;
      _incon      = false;
      _outputX    = 0;
      _outputWord = 0;
      _dbc        = 0;
      _bitsMerged = 0;
   }

   private void nextScanLine() {
      _outputWord = _fa;
      _outputX++;
      if (_outputX == BandBuffer.SCANLINES) {
         switchBuffers();
      }
   }

   private void switchBuffers() {
      final BandBuffer image = _image;
      _image   = _output;
      _output  = image;
      _outputX = 0;
      _incon   = !_incon;
      _behind  = _behind || !_goAway;
      _goAway  = false;
      updateWakeup();
   }

   private void merge(boolean sourceBit) {
      if (sourceBit && _characterY < BandBuffer.SCANLINE_BITS) {
         _image.setBit(_characterX, _characterY, inkBit(_characterX, _characterY));
      }
      _characterY++;
      _bitsMerged++;
      if (_characterY == _y + _height) {
         _characterY = _y;
         _characterX++;
         _width--;
         _iacs = _characterX < BandBuffer.SCANLINES && _width >= 0;
      }
   }

   private boolean inkBit(int x, int y) {
      return (((_ink[x] & 0xFFFF) >> (Word16.BITS - 1 - y % Word16.BITS)) & 1) != 0;
   }

   private int fontBit() {
      return _dbc + _bitsMerged;
   }

   private void updateWakeup() {
      if (_run && (_refresh || !_goAway)) {
         _wakeups.assertWakeup(Task.ORBIT);
      }
      else {
         _wakeups.removeWakeup(Task.ORBIT);
      }
   }

   private void restoreBuffers(boolean imageIsB) {
      _image  = imageIsB ? _bufferB : _bufferA;
      _output = imageIsB ? _bufferA : _bufferB;
   }

   public OrbitController(Scheduler scheduler, PriorityEncoder wakeups, ROSInterface ros) {
      _scheduler     = scheduler;
      _wakeups       = wakeups;
      _ros           = ros;
      _refreshTimer  = new OrbitRefreshTimer();
      _eip           = new OrbitEIP();
      _run           = false;
      _refresh       = false;
      _iacs          = false;
      _goAway        = false;
      _slotTake      = false;
      _statusAddress = 0;
      _fa            = 0;
      _bufferA       = new BandBuffer();
      _bufferB       = new BandBuffer();
      _image         = _bufferA;
      _output        = _bufferB;
      _incon         = false;
      _behind        = false;
      _outputX       = 0;
      _outputWord    = 0;
      _rob           = (short) 0;
      _x             = 0;
      _y             = 0;
      _height        = 0;
      _dbc           = 0;
      _width         = 0;
      _characterX    = 0;
      _characterY    = 0;
      _bitsMerged    = 0;
      for (int x = 0; x < BandBuffer.SCANLINES; x++) {
         _ink[x] = (short) 0;
      }
   }

   public final void reset() {
      connectEvents();
      _scheduler.schedule(_refreshTimer, OrbitController.REFRESH_NANOSECONDS);
   }

   public final void refreshTimer(long skew) {
      _refresh = true;
      _scheduler.schedule(_refreshTimer, OrbitController.REFRESH_NANOSECONDS - skew);
      updateWakeup();
   }

   public final boolean refresh() {
      return _refresh;
   }

   @Override
   public void startf(short bus) {
      if ((bus & 0xFFFF & OrbitController.SOFTWARE_BOOT) != 0) {
         boot();
      }
      if ((bus & 0xFFFF & OrbitController.PRINTERS) != 0) {
         _run    = true;
         _iacs   = false;
         _goAway = false;
         updateWakeup();
      }
   }

   public final void block() {
      _run = false;
      updateWakeup();
   }

   public final void boot() {
      block();
   }

   public final void control(short word) {
      if ((word & 0xFFFF & OrbitController.RESET) != 0) {
         resetOrbit();
      }
      if ((word & 0xFFFF & OrbitController.CLRFRESH) != 0) {
         _refresh = false;
      }
      if ((word & 0xFFFF & OrbitController.WHICH) == 0) {
         _statusAddress = ((word & 0xFFFF) >> OrbitController.AUX_SHIFT) & OrbitController.STATUS_ADDRESSES;
      }
      else {
         _fa = (word & 0xFFFF) >> OrbitController.AUX_SHIFT;
      }
      if ((word & 0xFFFF & OrbitController.SET_GOAWAY) != 0) {
         _goAway = true;
      }
      if ((word & 0xFFFF & OrbitController.CLR_BEHIND) != 0) {
         _behind = false;
      }
      if ((word & 0xFFFF & OrbitController.ESS) != 0) {
         _slotTake = (word & 0xFFFF & OrbitController.SLOTTAKE) != 0;
      }
      updateWakeup();
   }

   public final short status() {
      return Word16.fromInt((_behind ? OrbitController.BEHIND : 0) | OrbitController.STABLE_ROS | (_incon ? OrbitController.INCON : 0)
            | _ros.statusNibble(_statusAddress));
   }

   public final void xy(short word) {
      _x = OrbitController.X.extractFrom(word);
      _y = OrbitController.Y.extractFrom(word);
   }

   public final void height(short word) {
      _height = BandBuffer.SCANLINE_BITS - OrbitController.MINUS_HEIGHT.extractFrom(word);
   }

   public final void dbcWidthSet(short word) {
      _dbc        = OrbitController.DBC.extractFrom(word);
      _width      = OrbitController.WIDTH.extractFrom(word);
      _iacs       = true;
      _characterX = _x;
      _characterY = _y;
      _bitsMerged = 0;
   }

   public final void fontData(short word) {
      int bit = Word16.BITS - 1 - fontBit() % Word16.BITS;
      while (_iacs && bit >= 0) {
         merge((((word & 0xFFFF) >> bit) & 1) != 0);
         bit--;
      }
   }

   public final void ink(short word) {
      _ink[_x] = word;
   }

   public final short deltaWC() {
      return Word16.fromInt(fontBit() / Word16.BITS);
   }

   public final short dbcWidthRead() {
      return Word16.fromInt((fontBit() % Word16.BITS) << OrbitController.DBC_SHIFT | OrbitController.WIDTH.extractFrom(Word16.fromInt(_width)));
   }

   public final boolean iacs() {
      return _iacs;
   }

   public final EIPInterface eip() {
      return _eip;
   }

   public final boolean slotTake() {
      return _slotTake;
   }

   public final int fa() {
      return _fa;
   }

   public final short outputData() {
      final short word = _rob;
      _rob = _output.readAndClear(_outputX, _outputWord);
      _outputWord++;
      if (_outputWord == BandBuffer.SCANLINE_WORDS) {
         nextScanLine();
      }
      return word;
   }

   public final void rosCommand(short word) {
      _ros.command(word);
   }

   public final void connectROS(ROSInterface ros) {
      _ros = ros;
   }

   public final void registerEvents() {
      _scheduler.add("Orbit refresh timer", _refreshTimer);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeBool("RUN", _run);
      writer.writeBool("REFRESH", _refresh);
      writer.writeBool("IACS", _iacs);
      writer.writeBool("GOAWAY", _goAway);
      writer.writeBool("SLOTTAKE", _slotTake);
      writer.writeInt("statusAddress", _statusAddress);
      writer.writeInt("FA", _fa);
      writer.openSection("band buffer A");
      _bufferA.saveTo(writer);
      writer.closeSection();
      writer.openSection("band buffer B");
      _bufferB.saveTo(writer);
      writer.closeSection();
      writer.writeBool("imagesInBufferB", _image == _bufferB);
      writer.writeBool("INCON", _incon);
      writer.writeBool("BEHIND", _behind);
      writer.writeInt("outputX", _outputX);
      writer.writeInt("outputWord", _outputWord);
      writer.writeWord("ROB", _rob);
      writer.openBlock("INK");
      for (int x = 0; x < BandBuffer.SCANLINES; x++) {
         writer.appendWord(_ink[x]);
      }
      writer.closeBlock();
      writer.writeInt("x", _x);
      writer.writeInt("y", _y);
      writer.writeInt("height", _height);
      writer.writeInt("DBC", _dbc);
      writer.writeInt("width", _width);
      writer.writeInt("characterX", _characterX);
      writer.writeInt("characterY", _characterY);
      writer.writeInt("bitsMerged", _bitsMerged);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _run           = reader.readBool("RUN", _run);
      _refresh       = reader.readBool("REFRESH", _refresh);
      _iacs          = reader.readBool("IACS", _iacs);
      _goAway        = reader.readBool("GOAWAY", _goAway);
      _slotTake      = reader.readBool("SLOTTAKE", _slotTake);
      _statusAddress = reader.readInt("statusAddress", _statusAddress);
      _fa            = reader.readInt("FA", _fa);
      reader.openSection("band buffer A");
      _bufferA.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("band buffer B");
      _bufferB.restoreFrom(reader);
      reader.closeSection();
      restoreBuffers(reader.readBool("imagesInBufferB", _image == _bufferB));
      _incon      = reader.readBool("INCON", _incon);
      _behind     = reader.readBool("BEHIND", _behind);
      _outputX    = reader.readInt("outputX", _outputX);
      _outputWord = reader.readInt("outputWord", _outputWord);
      _rob        = reader.readWord("ROB", _rob);
      reader.openBlock("INK", BandBuffer.SCANLINES);
      for (int x = 0; x < BandBuffer.SCANLINES; x++) {
         _ink[x] = reader.nextWord(_ink[x]);
      }
      reader.closeBlock();
      _x          = reader.readInt("x", _x);
      _y          = reader.readInt("y", _y);
      _height     = reader.readInt("height", _height);
      _dbc        = reader.readInt("DBC", _dbc);
      _width      = reader.readInt("width", _width);
      _characterX = reader.readInt("characterX", _characterX);
      _characterY = reader.readInt("characterY", _characterY);
      _bitsMerged = reader.readInt("bitsMerged", _bitsMerged);
      connectEvents();
   }

   public void dispose() {
   }

}
