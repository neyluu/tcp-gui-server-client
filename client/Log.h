#ifndef TCP_LOG_H
#define TCP_LOG_H

#include <string>

class Log
{
public:
   enum LogType
   {
      ERROR,
      INFO,
      WARNING,
      SENT,
      RECEIVED
   };

   Log(LogType logType, std::string message)
      : logType(logType), message(message) {}

   LogType logType;
   std::string message;

   std::string stringLogType() const
   {
      switch(logType)
      {
      case ERROR:
         return "ERROR";
      case INFO:
         return "INFO";
      case WARNING:
         return "WARNING";
      case SENT:
         return "SENT";
      case RECEIVED:
         return "RECEIVED";
      }

      return "UNKNOWN";
   }
};


#endif //TCP_LOG_H