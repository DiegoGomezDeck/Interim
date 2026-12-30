package com.consultar.interim.host.log;

public interface LogSink {

   void dispose();

   void write(final String line);

}
