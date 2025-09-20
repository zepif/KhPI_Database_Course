#ifndef ITICKET_REPOSITORY_H
#define ITICKET_REPOSITORY_H

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

struct Ticket {
    std::uint64_t id{};
    std::string event;
    std::string holder;
    std::string date;
    double price{};

    Ticket() = default;
    Ticket(std::string e, std::string h, std::string d, double p)
        : id(0), event(std::move(e)), holder(std::move(h)), date(std::move(d)), price(p)
    {
    }
};

class ITicketRepository
{
public:
    virtual ~ITicketRepository() = default;
    virtual std::optional<Ticket> Create(const Ticket &ticket) = 0;
    virtual std::optional<Ticket> Update(std::uint64_t id, const Ticket &ticket) = 0;
    virtual std::optional<Ticket> Remove(std::uint64_t id) = 0;
    virtual std::optional<Ticket> GetById(std::uint64_t id) const = 0;
    virtual std::vector<Ticket> GetAll(std::size_t offset, std::size_t limit) const = 0;
    virtual std::size_t Count() const = 0;
};

#endif
