#pragma once

#include <queue>

class Wave {
public:
    class Command {
    public:
        enum CommandType {
            SPAWN_ZOMBIE,
            SPAWN_NPC,
            WAIT
        };

        Command(CommandType type, float seconds = 0);

        CommandType type;
        float seconds;
    };

    // Cada metodo enfileira comandos e retorna a propria wave, para encadear.
    Wave& Zombies(int count);
    Wave& NPCs(int count);
    Wave& Wait(float seconds);

    std::queue<Command> commands;
};
