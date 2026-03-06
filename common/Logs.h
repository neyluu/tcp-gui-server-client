#ifndef TCP_GUI_SERVER_CLIENT_LOGS_H
#define TCP_GUI_SERVER_CLIENT_LOGS_H

#include <vector>
#include <mutex>

#include "Log.h"

class Logs
{
public:
    void add(Log log)
    {
        std::unique_lock lock(m_mutex);
        m_logs.push_back(log);
    }

    std::vector<Log> getAll()
    {
        std::unique_lock lock(m_mutex);
        return m_logs;
    }

private:
    std::mutex m_mutex;
    std::vector<Log> m_logs;
};


#endif //TCP_GUI_SERVER_CLIENT_LOGS_H