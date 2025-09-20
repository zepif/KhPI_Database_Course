#include "stl_ticket_repository.h"
#include <algorithm>

StlTicketRepository::StlTicketRepository() : nextId_(1) {}

std::optional<Ticket> StlTicketRepository::Create(const Ticket &ticket)
{
    Ticket t = ticket;
    t.id = nextId_.fetch_add(1);
    data_[t.id] = t;
    return t;
}

std::optional<Ticket> StlTicketRepository::Update(std::uint64_t id, const Ticket &ticket)
{
    auto it = data_.find(id);
    if (it == data_.end()) {
        return std::nullopt;
    }
    Ticket t = ticket;
    t.id = id;
    it->second = t;
    return it->second;
}

std::optional<Ticket> StlTicketRepository::Remove(std::uint64_t id)
{
    auto it = data_.find(id);
    if (it == data_.end()) {
        return std::nullopt;
    }
    Ticket removed = it->second;
    data_.erase(it);
    return removed;
}

std::optional<Ticket> StlTicketRepository::GetById(std::uint64_t id) const
{
    auto it = data_.find(id);
    if (it == data_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::vector<Ticket> StlTicketRepository::GetAll(std::size_t offset, std::size_t limit) const
{
    std::vector<Ticket> v;
    v.reserve(data_.size());
    for (const auto &kv : data_) {
        v.push_back(kv.second);
    }
    std::sort(v.begin(), v.end(), [](const Ticket &a, const Ticket &b) { return a.id < b.id; });
    if (offset >= v.size()) {
        return {};
    }
    auto start = v.begin() + static_cast<std::ptrdiff_t>(offset);
    auto end = limit == 0 ? v.end() : std::min(v.end(), start + static_cast<std::ptrdiff_t>(limit));
    return std::vector<Ticket>(start, end);
}

std::size_t StlTicketRepository::Count() const
{
    return data_.size();
}
