#include "stl_ticket_repository.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    StlTicketRepository repo;

    auto t1 = repo.Create(Ticket("A", "u1", "2025-09-09", 10.0));
    auto t2 = repo.Create(Ticket("B", "u2", "2025-09-10", 20.0));
    auto t3 = repo.Create(Ticket("C", "u3", "2025-09-11", 30.0));
    assert(t1.has_value() && t2.has_value() && t3.has_value());
    assert(repo.Count() == 3);

    auto g1 = repo.GetById(t2->id);
    assert(g1.has_value());
    assert(g1->event == "B");

    auto upd = repo.Update(t2->id, Ticket("B2", "u2x", "2025-09-12", 25.0));
    assert(upd.has_value());
    assert(upd->event == "B2");
    auto g2 = repo.GetById(t2->id);
    assert(g2.has_value() && g2->holder == "u2x");

    auto del = repo.Remove(t1->id);
    assert(del.has_value());
    assert(repo.Count() == 2);
    auto missing = repo.GetById(t1->id);
    assert(!missing.has_value());

    auto page0 = repo.GetAll(0, 1);
    assert(page0.size() == 1);
    assert(page0[0].id == t2->id);

    auto page1 = repo.GetAll(1, 1);
    assert(page1.size() == 1);
    assert(page1[0].id == t3->id);

    auto page2 = repo.GetAll(2, 1);
    assert(page2.empty());

    auto all = repo.GetAll(0, 10);
    assert(all.size() == 2);

    std::cout << "Tests are passed!";
    return 0;
}
