#include "Wave.h"

Wave::Command::Command(CommandType type, float seconds) : type(type), seconds(seconds) {
}

Wave& Wave::Zombies(int count) {
    for (int i = 0; i < count; i++) {
        commands.push(Command(Command::SPAWN_ZOMBIE));
    }
    return *this;
}

Wave& Wave::NPCs(int count) {
    for (int i = 0; i < count; i++) {
        commands.push(Command(Command::SPAWN_NPC));
    }
    return *this;
}

Wave& Wave::Wait(float seconds) {
    commands.push(Command(Command::WAIT, seconds));
    return *this;
}
