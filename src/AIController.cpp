#include "AIController.h"
#include "GameObject.h"
#include "Character.h"

static const float REST_TIME = 1.5f;
static const float CLOSE_ENOUGH = 200.0f;

int AIController::npcCounter = 0;

AIController::AIController(GameObject& associated) : Component(associated) {
    state = RESTING;
    npcCounter++;
}

AIController::~AIController() {
    npcCounter--;
}

void AIController::Update(float dt) {
    Character* self = associated.GetComponent<Character>();
    Character* player = Character::player;

    if (self == nullptr || !self->IsAlive() || player == nullptr || !player->IsAlive()) {
        return;
    }

    if (state == RESTING) {
        restTimer.Update(dt);

        if (restTimer.Get() > REST_TIME) {
            destination = player->GetCenter();
            state = MOVING;
        }
        return;
    }

    Vec2 toDestination = destination - associated.box.Center();

    if (toDestination.Magnitude() > CLOSE_ENOUGH) {
        self->Issue(Character::Command(Character::Command::MOVE, toDestination.x, toDestination.y));
    } else {
        Vec2 target = player->GetCenter();
        self->Issue(Character::Command(Character::Command::SHOOT, target.x, target.y));
        restTimer.Restart();
        state = RESTING;
    }
}

void AIController::Render() {
}

int AIController::GetCount() {
    return npcCounter;
}
