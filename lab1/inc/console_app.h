#ifndef CONSOLE_APP_H
#define CONSOLE_APP_H

#include "iticket_repository.h"
#include <memory>

class ConsoleApp
{
public:
    explicit ConsoleApp(std::unique_ptr<ITicketRepository> repo);
    int Run();

private:
    std::unique_ptr<ITicketRepository> repo_;
    bool HandleLine(const std::string &line);
    void CmdCreate(std::istringstream &iss);
    void CmdUpdate(std::istringstream &iss);
    void CmdDelete(std::istringstream &iss);
    void CmdGet(std::istringstream &iss);
    void CmdList(std::istringstream &iss);
};

#endif
