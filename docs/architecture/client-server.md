# Blockcraft Client and Server Architecture v1

![Client and server component hierarchy](client-server.svg)

[Editable SVG source](client-server.svg)

Each game manager runs a game loop on a fixed tick schedule and calls the different systems in a fixed execution order, which then updates the mutable game state. Network adapters exchange messages directly and queue incoming messages for the next tick. The client and server share protocol types and movement and collision code.

- **Server** — Drain pending commands, validate and apply movement against the current terrain, then validate and apply block edits. Publish snapshots at a fixed rate.
- **Client** — Apply incoming snapshots before advancing local prediction. Restore the authoritative local player state, discard acknowledged inputs, and replay pending inputs against the updated terrain. Render the predicted local player, interpolate remote players, and display confirmed block edits.

[Implementation checklist](implementation-checklist.md)

## Client sequence

```mermaid
sequenceDiagram
    participant Server
    participant Net as Network adapter
    participant Game as Main thread / Game manager
    participant GLFW
    participant Play as Input and prediction
    participant View as Renderer

    loop Each frame while the window is open
        Game->>GLFW: Poll events
        GLFW->>Play: Update held controls and buffer one-shot actions
        Game->>Net: Poll for available updates without blocking
        Net-->>Game: Queue received snapshots and confirmed block changes
        Game->>Game: Add elapsed time to the tick accumulator
        loop Zero or more fixed ticks, up to the catch-up limit
            opt Authoritative updates queued
                Game->>Play: Apply terrain changes, restore local state, and replay unacknowledged inputs
            end
            Game->>Play: Consume tick input and predict local movement
            Game->>Net: Queue sequenced input and any block-edit commands
            Game->>Game: Subtract one tick duration from the accumulator
        end
        Game->>Net: Flush outgoing commands without blocking
        Net-)Server: Send available commands
        Game->>View: Draw predicted local state and interpolate remote players with OpenGL
        Game->>GLFW: Swap buffers
    end
```

## Server sequence

```mermaid
sequenceDiagram
    participant Client
    participant Net as Network adapter
    participant Game as Server game manager
    participant World as World simulation

    Client->>Net: Receive and queue commands
    loop Fixed server tick
        Game->>Net: Drain pending commands
        Game->>World: Validate and apply movement, then apply valid block edits
        opt Snapshot due
            Game->>World: Read authoritative state and latest applied input sequences
            Game->>Net: Publish snapshots and confirmed block changes
            Net->>Client: Authoritative update
        end
    end
```
