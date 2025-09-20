#ifndef STL_TICKET_REPOSITORY_H
#define STL_TICKET_REPOSITORY_H

#include "iticket_repository.h"
#include <atomic>
#include <unordered_map>

class StlTicketRepository : public ITicketRepository
{
public:
    StlTicketRepository();
    std::optional<Ticket> Create(const Ticket &ticket) override;
    std::optional<Ticket> Update(std::uint64_t id, const Ticket &ticket) override;
    std::optional<Ticket> Remove(std::uint64_t id) override;
    std::optional<Ticket> GetById(std::uint64_t id) const override;
    std::vector<Ticket> GetAll(std::size_t offset, std::size_t limit) const override;
    std::size_t Count() const override;

private:
    std::unordered_map<std::uint64_t, Ticket> data_;
    std::atomic<std::uint64_t> nextId_;
};

#endif
