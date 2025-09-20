#include "console_app.h"
#include "stl_ticket_repository.h"

int main()
{
    auto repo = std::make_unique<StlTicketRepository>();
    ConsoleApp app(std::move(repo));
    return app.Run();
}
