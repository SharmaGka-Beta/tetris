# Multiplayer Terminal Tetris

A two-player Tetris game for the terminal, written in C with ncurses, POSIX sockets and pthreads. Play over a local network, with extra players joining as spectators.

## Features

- Head-to-head play, with both players getting the same piece sequence
- Spectator mode
- When Player 2 leaves, a waiting spectator is promoted
- Soft drop, line clears, levels and combo scoring
- The winner is shown after both players top out, followed by a rematch

## Requirements

- Linux (on Windows, use WSL)
- GCC
- ncurses


## Build and run

Clone into the repository.
```bash
git clone https://github.com/SharmaGka-Beta/tetris
cd tetris
```

Build and run
```bash
make
./build/tetris
```

## How to play

1. One player chooses **Host**. Their IP address appears at the bottom of the screen.
2. The second player chooses **Join** and enters that address.
3. Both players press `r` to ready up. Press `r` again before the game starts to cancel.
4. Anyone who joins after that becomes a spectator.

When both players have topped out, the higher score wins.

If the host quits, the game ends for everyone.

## Controls

| Key | Action |
|---|---|
| Left / Right arrow | Move piece |
| Down arrow | Soft drop |
| a / d | Rotate left / right |
| r | Ready / not ready |
| q | Quit |

Spectators can only use `q`.

## Network notes

- All players must be able to reach the host, normally by being on the same local network.
- Allow the game's TCP port through the host's firewall.
- IP detection only checks the `wlo1` interface. If yours has a different name, find your address with `ip addr`.