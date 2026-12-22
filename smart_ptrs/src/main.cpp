#include "my_unique_ptr.hpp"
#include "my_shared_ptr.hpp"
#include "my_weak_ptr.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <memory>

using namespace std;

// weak_ptr example
//
// A Player can enter many Events, and an Event has many Players, so each side
// needs a pointer to the other.
//
//   Event  --shared_ptr-->  Player    (an event keeps its players alive)
//   Player --weak_ptr---->  Event     (a player only *observes* its events)
//
// Build normally to see every Event destroyed when the tournament ends.
// Build with -DSTRONG_CYCLE to make the Player -> Event link a shared_ptr as
// well: the two sides now keep each other alive and NO destructor ever runs.

class Event;

#ifdef STRONG_CYCLE
using EventLink = std::shared_ptr<Event>;     // cycle: Event <-> Player
static std::shared_ptr<Event> promote(const EventLink& l) { return l; }
#else
using EventLink = std::weak_ptr<Event>;       // no ownership: breaks the cycle
static std::shared_ptr<Event> promote(const EventLink& l) { return l.lock(); }
#endif

class Player {
public:
    explicit Player(std::string name) : name(std::move(name)) {}
    ~Player() {
        std::cout << "  [destroyed] Player " << name << std::endl;
    }

    void Register(const std::shared_ptr<Event>& event) {
        enrolledEvents.push_back(event);
    }

    // Defined after Event, because it needs Event's full definition.
    void list_events() const;

    // Drop links to events that no longer exist.
    void end_tournament() {
        std::erase_if(enrolledEvents, [](const auto& link) { return !promote(link); });
    }

    const std::string name;

private:
    std::vector<EventLink> enrolledEvents;
};

class Event {
public:
    explicit Event(std::string name) : name(std::move(name)) {}

    void Register(const std::shared_ptr<Player>& player) {
        players.push_back(player);
    }

    ~Event() {
        std::cout << "  [destroyed] Event " << name << std::endl;
        for (const auto& player : players) {
            player->end_tournament();
        }
    }

    const std::string name;

private:
    std::vector<std::shared_ptr<Player>> players;
};

void Player::list_events() const {
    std::cout << "  " << name << " is registered for " << enrolledEvents.size() << " event(s):";
    for (const auto& link : enrolledEvents) {
        // lock(): "give me a shared_ptr if the event is still alive"
        if (auto event = promote(link))
            std::cout << " " << event->name;
        else
            std::cout << " <ended>";
    }
    std::cout << std::endl;
}

void Register(const std::shared_ptr<Event>& event, const std::shared_ptr<Player>& player) {
    event->Register(player);
    player->Register(event);
}

int main() {

    // Players have a longer life span than events
    auto mithun = make_shared<Player>("Mithun");
    auto anton  = make_shared<Player>("Anton");
    auto arash  = make_shared<Player>("Arash");
    auto vlatko = make_shared<Player>("Vlatko");

    std::cout << "== Tournament starts ==" << std::endl;
    {
        auto juniorEvent  = make_shared<Event>("Junior");
        auto youthEvent   = make_shared<Event>("Youth");
        auto mensEvent    = make_shared<Event>("Mens");
        auto veteranEvent = make_shared<Event>("Veteran");

        Register(juniorEvent, arash);
        Register(youthEvent, arash);
        Register(youthEvent, anton);
        Register(mensEvent, anton);
        Register(youthEvent, mithun);
        Register(youthEvent, vlatko);
        Register(veteranEvent, mithun);
        Register(veteranEvent, vlatko);

        std::cout << "== Tournament underway ==" << std::endl;
        std::cout << "  Youth event: use_count = " << youthEvent.use_count()
                  << "  (only 'youthEvent' owns it; players just observe)" << std::endl;
        std::cout << "  Arash:  use_count = " << arash.use_count()
                  << "  (arash + Junior + Youth keep him alive)" << std::endl;
        mithun->list_events();
        arash->list_events();
        std::cout << "== Leaving scope: events go away ==" << std::endl;
    }

    std::cout << "== Tournament ends ==" << std::endl;
    std::cout << "  Arash:  use_count = " << arash.use_count() << "  (events released their hold)" << std::endl;
    mithun->list_events();
    arash->list_events();

    std::cout << "== Program ends: players go away ==" << std::endl;
    return 0;
}
