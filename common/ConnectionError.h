#ifndef TCP_GUI_SERVER_CLIENT_CONNECTIONERROR_H
#define TCP_GUI_SERVER_CLIENT_CONNECTIONERROR_H
#include <stdexcept>

class ConnectionError : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

#endif //TCP_GUI_SERVER_CLIENT_CONNECTIONERROR_H
