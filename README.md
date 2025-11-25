# SupraclientC

SupraclientC is a C++ implementation of a Kaillera client, designed to enable online multiplayer functionality for various emulators. This project is an unofficially updated version of Supraclient, based on the original source v87.9 (03-30-2008), featuring bug fixes and improvements.

## Overview

Kaillera is a middleware that allows emulators to play games over the internet. SupraclientC acts as the `kailleraclient.dll` that emulators load to interface with Kaillera servers. It provides a user interface for:
*   Browsing and querying Kaillera servers.
*   Joining game lobbies.
*   Chatting with other users.
*   Creating and hosting games.
*   Synchronizing inputs between players during gameplay.

## Features

*   **Server Browser**: Query master servers (Kaillera and Anti3D) to find active game servers.
*   **Game Lobby**: Join servers to chat and see available games.
*   **Game Hosting**: Create games for others to join.
*   **P2P Support**: (Experimental/Legacy) Peer-to-peer connection capabilities.
*   **Customization**: Configurable via `supraclient.ini`.
*   **Enhanced UI**: Features a rich edit control for chat, user lists, and game lists.

## Installation & Usage

1.  **Build**: Compile the project to generate `kailleraclient.dll`.
2.  **Install**: Place the `kailleraclient.dll` into the root directory of your compatible emulator (e.g., MAME, Kawaks, Project64).
3.  **Run**: Start your emulator and launch the "Kaillera Netplay" feature (usually found in the File menu).
4.  **Connect**:
    *   The client window will appear.
    *   Enter a username.
    *   Click "Servers" to browse the list or enter a server IP directly.
    *   Join a server to chat or play.

## Configuration (`supraclient.ini`)

The client saves settings to `supraclient.ini` in the same directory. Key settings include:
*   `Nick`: Your username.
*   `Quit`: Quit message.
*   `Connection`: Connection type setting (LAN, Excellent, Good, etc.).
*   `ServerTab`: Last selected server tab.
*   `Recent_*` / `Favorite_*`: Saved server lists.

## Building the Project

### Prerequisites
*   Visual Studio (Project files are for VS 2010+, but likely compatible with newer versions).
*   Windows SDK.

### Steps
1.  Open `SupraclientC.sln` in Visual Studio.
2.  Select the desired configuration (Debug/Release) and platform (Win32).
3.  Build the solution.
4.  The output `kailleraclient.dll` will be in the build directory.

## Project Structure

*   `kailleraclient.cpp`: The main source file containing the bulk of the implementation, including UI handling, network logic, and the exported Kaillera API functions.
*   `kailleraclient.h`: Header file defining the exported Kaillera API and key structures.
*   `kailleramessages.h`: Header file defining network message protocols, UI constants, and helper structures.

## Credits

*   **Original Author**: Christophe Thibault (Kaillera API)
*   **Supraclient Author**: SupraFast - Daniel Strusser
*   **Contributors**: Trac, Moosehead, r@z, Morphus56K, Paramount, Agenda Suicide, okaygo.

## License

See the `LICENSE` file for details.

## Game Synchronization & Frame Delay

Understanding how SupraclientC handles network synchronization is crucial for optimal gameplay experience. The client uses a delay-based netcode implementation.

### Key Concepts

*   **Connection Type (Packet Batching)**: This setting determines how many frames of input are bundled into a single network packet.
    *   **LAN (60 pkts/s)**: Sends every frame. Lowest latency, highest bandwidth.
    *   **Excellent (30 pkts/s)**: Batches 2 frames.
    *   **Good (20 pkts/s)**: Batches 3 frames.
    *   **Average (15 pkts/s)**: Batches 4 frames.
    *   **Low (12 pkts/s)**: Batches 5 frames.
    *   **Bad (10 pkts/s)**: Batches 6 frames.
    *   *Trade-off*: Lower settings reduce network load but increase input latency because the client must wait for the batch to fill before sending.

*   **Frame Delay**: This is the number of frames the client waits before executing local inputs. This delay acts as a buffer to allow time for inputs from other players to arrive over the network.
    *   If `Frame Delay = 2`, your input at Frame X will be executed at Frame X+2.
    *   Higher frame delay smooths out network jitter but makes controls feel less responsive.

### The Synchronization Loop

The core logic resides in `kailleraModifyPlayValues`:

1.  **Input Collection**: The emulator passes the local player's input for the current frame.
2.  **Buffering**: Inputs are buffered locally until enough frames are collected to match the **Connection Type** setting (e.g., 3 frames for "Good").
3.  **Transmission**: Once the batch is full, the packet is sent to the server.
4.  **Initial Delay**: At the start of the game, the client waits for a specific number of frames (`inputFrame`) calculated as:
    `inputFrame = ConnectionType * (FrameDelay + 1)`
    This ensures that all clients have a buffer of inputs before the game simulation advances.
5.  **Execution**: Once the delay period is passed, the client retrieves the combined inputs for all players (local + remote) for the current game frame and passes them back to the emulator.
