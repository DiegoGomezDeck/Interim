package com.consultar.interim.host.audio;

import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;

public class AudioSampleQueue {

   private ArrayList<StampedSample> _samples;
   private int                      _first;
   private int                      _size;

   private boolean isFull() {
      return _size == SharedConversions.toInt(_samples.size());
   }

   private int indexAt(int position) {
      return (_first + position) % SharedConversions.toInt(_samples.size());
   }

   private StampedSample last() {
      return _samples.get(SharedConversions.toIndex(indexAt(_size - 1)));
   }

   public AudioSampleQueue(int capacity) {
      _samples = new ArrayList<>();
      _first   = 0;
      _size    = 0;
      for (int place = 0; place < capacity; place++) {
         _samples.add(new StampedSample(0, (short) 0));
      }
   }

   public final boolean isEmpty() {
      return _size == 0;
   }

   public final void add(long cycle, short sample) {
      if (isFull()) {
         removeFirst();
      }
      _samples.get(SharedConversions.toIndex(indexAt(_size))).restamp(cycle, sample);
      _size++;
   }

   public final StampedSample first() {
      return _samples.get(SharedConversions.toIndex(_first));
   }

   public final void removeFirst() {
      _first = indexAt(1);
      _size--;
   }

   public final void removeStoredAfter(long cycle) {
      while (!isEmpty() && last().cycle() > cycle) {
         _size--;
      }
   }

   public void dispose() {
   }

}
