#include "console_app.h"
#include <iomanip>
#include <iostream>
#include <sstream>

ConsoleApp::ConsoleApp(std::unique_ptr<ITicketRepository> repo) : repo_(std::move(repo)) {}

int ConsoleApp::Run()
{
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        if (!HandleLine(line)) {
            break;
        }
    }
    return 0;
}

bool ConsoleApp::HandleLine(const std::string &line)
{
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;
    if (cmd == "create") {
        CmdCreate(iss);
    } else if (cmd == "update") {
        CmdUpdate(iss);
    } else if (cmd == "delete") {
        CmdDelete(iss);
    } else if (cmd == "get") {
        CmdGet(iss);
    } else if (cmd == "list") {
        CmdList(iss);
    } else if (cmd == "quit" || cmd == "exit") {
        return false;
    } else if (!cmd.empty()) {
        std::cout << "unknown\n";
    }
    return true;
}

void ConsoleApp::CmdCreate(std::istringstream &iss)
{
    Ticket in{};
    iss >> std::quoted(in.event) >> std::quoted(in.holder) >> std::quoted(in.date) >> in.price;
    auto res = repo_->Create(in);
    if (!res) {
        std::cout << "error\n";
        return;
    }
    std::cout << res->id << "\n";
}

void ConsoleApp::CmdUpdate(std::istringstream &iss)
{
    std::uint64_t id{};
    Ticket in{};
    iss >> id >> std::quoted(in.event) >> std::quoted(in.holder) >> std::quoted(in.date) >> in.price;
    auto res = repo_->Update(id, in);
    if (!res) {
        std::cout << "not_found\n";
        return;
    }
    std::cout << res->id << "\n";
}

void ConsoleApp::CmdDelete(std::istringstream &iss)
{
    std::uint64_t id{};
    iss >> id;
    auto res = repo_->Remove(id);
    if (!res) {
        std::cout << "not_found\n";
        return;
    }
    std::cout << res->id << "\n";
}

void ConsoleApp::CmdGet(std::istringstream &iss)
{
    std::uint64_t id{};
    iss >> id;
    auto res = repo_->GetById(id);
    if (!res) {
        std::cout << "not_found\n";
        return;
    }
    std::cout << res->id << " " << std::quoted(res->event) << " " << std::quoted(res->holder) << " "
              << std::quoted(res->date) << " " << res->price << "\n";
}

void ConsoleApp::CmdList(std::istringstream &iss)
{
    std::size_t page{};
    std::size_t pageSize{};
    iss >> page >> pageSize;
    std::size_t offset = page * pageSize;
    auto v = repo_->GetAll(offset, pageSize);
    for (const auto &t : v) {
        std::cout << t.id << " " << std::quoted(t.event) << " " << std::quoted(t.holder) << " " << std::quoted(t.date)
                  << " " << t.price << "\n";
    }
    std::cout << "total " << repo_->Count() << "\n";
}
