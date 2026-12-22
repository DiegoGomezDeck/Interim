package com.consultar.interim.orbit;

import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.cpu.SIOBoard;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.ScheduledEvents;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.words.Word16;

public class OrbitController implements SIOBoard {

   private static final int  BEHIND              = 020;
   private static final int  STABLE_ROS          = 040;
   private static final int  INCON               = 0100;
   private static final int  RESET               = 1;
   private static final int  CLRFRESH            = 2;
   private static final int  WHICH               = 4;
   private static final int  SET_GOAWAY          = 010;
   private static final int  CLR_BEHIND          = 020;
   private static final int  SLOTTAKE            = 0100;
   private static final int  ESS                 = 0200;
   private static final int  AUX_SHIFT           = 8;
   private static final int  STATUS_ADDRESSES    = 077;
   private static final int  PRINTERS            = 4;
   private static final int  SOFTWARE_BOOT       = 0100000;
   private static final int  XY_X_SHIFT          = 12;
   private static final int  TWELVE_BITS         = 07777;
   private static final int  DBC_SHIFT           = 12;
   private static final long REFRESH_NANOSECONDS = 2000000;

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
   private boolean               _firstFontWord;
   private int                   _characterX;
   private int                   _characterY;
   private int                   _bitsMerged;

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
      return (((_ink[x] & 0xFFFF) >> (BandBuffer.WORD_BITS - 1 - y % BandBuffer.WORD_BITS)) & 1) != 0;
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
      _firstFontWord = false;
      _characterX    = 0;
      _characterY    = 0;
      _bitsMerged    = 0;
      for (int x = 0; x < BandBuffer.SCANLINES; x++) {
         _ink[x] = (short) 0;
      }
   }

   public final void reset() {
      _refreshTimer.connect(this);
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
      _x = (word & 0xFFFF) >> OrbitController.XY_X_SHIFT;
      _y = word & 0xFFFF & OrbitController.TWELVE_BITS;
   }

   public final void height(short word) {
      _height = BandBuffer.SCANLINE_BITS - (word & 0xFFFF & OrbitController.TWELVE_BITS);
   }

   public final void dbcWidthSet(short word) {
      _dbc           = (word & 0xFFFF) >> OrbitController.DBC_SHIFT;
      _width         = word & 0xFFFF & OrbitController.TWELVE_BITS;
      _iacs          = true;
      _firstFontWord = true;
      _characterX    = _x;
      _characterY    = _y;
      _bitsMerged    = 0;
   }

   public final void fontData(short word) {
      int bit = BandBuffer.WORD_BITS - 1 - (_firstFontWord ? _dbc : 0);
      _firstFontWord = false;
      while (_iacs && bit >= 0) {
         merge((((word & 0xFFFF) >> bit) & 1) != 0);
         bit--;
      }
   }

   public final void ink(short word) {
      _ink[_x] = word;
   }

   public final short deltaWC() {
      return Word16.fromInt((_dbc + _bitsMerged) / BandBuffer.WORD_BITS);
   }

   public final short dbcWidthRead() {
      return Word16.fromInt(((_dbc + _bitsMerged) % BandBuffer.WORD_BITS) << OrbitController.DBC_SHIFT | (_width & OrbitController.TWELVE_BITS));
   }

   public final boolean iacs() {
      return _iacs;
   }

   public final EIPInterface eip() {
      _eip.connect(this);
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

   public final void addEventsTo(ScheduledEvents events) {
      events.add(_refreshTimer);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeBool(_run);
      writer.writeBool(_refresh);
      writer.writeBool(_iacs);
      writer.writeBool(_goAway);
      writer.writeBool(_slotTake);
      writer.writeInt(_statusAddress);
      writer.writeInt(_fa);
      _bufferA.saveTo(writer);
      _bufferB.saveTo(writer);
      writer.writeBool(_image == _bufferB);
      writer.writeBool(_incon);
      writer.writeBool(_behind);
      writer.writeInt(_outputX);
      writer.writeInt(_outputWord);
      writer.writeWord(_rob);
      for (int x = 0; x < BandBuffer.SCANLINES; x++) {
         writer.writeWord(_ink[x]);
      }
      writer.writeInt(_x);
      writer.writeInt(_y);
      writer.writeInt(_height);
      writer.writeInt(_dbc);
      writer.writeInt(_width);
      writer.writeBool(_firstFontWord);
      writer.writeInt(_characterX);
      writer.writeInt(_characterY);
      writer.writeInt(_bitsMerged);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _run           = reader.readBool();
      _refresh       = reader.readBool();
      _iacs          = reader.readBool();
      _goAway        = reader.readBool();
      _slotTake      = reader.readBool();
      _statusAddress = reader.readInt();
      _fa            = reader.readInt();
      _bufferA.restoreFrom(reader);
      _bufferB.restoreFrom(reader);
      restoreBuffers(reader.readBool());
      _incon      = reader.readBool();
      _behind     = reader.readBool();
      _outputX    = reader.readInt();
      _outputWord = reader.readInt();
      _rob        = reader.readWord();
      for (int x = 0; x < BandBuffer.SCANLINES; x++) {
         _ink[x] = reader.readWord();
      }
      _x             = reader.readInt();
      _y             = reader.readInt();
      _height        = reader.readInt();
      _dbc           = reader.readInt();
      _width         = reader.readInt();
      _firstFontWord = reader.readBool();
      _characterX    = reader.readInt();
      _characterY    = reader.readInt();
      _bitsMerged    = reader.readInt();
      _refreshTimer.connect(this);
   }

   public void dispose() {
   }

}
