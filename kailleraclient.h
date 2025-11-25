/*
  Kaillera client API v0.84
  (c) 2001 Christophe Thibault

  History:
  0.84:
  * added moreInfos callback
  0.83: added clientDropped callback
  0.8 : added
  * in-game chat function/callback
  0.72: added kailleraEndGame() method
  added
  * kailleraGetVersion() method
  0.7:  modified kailleraModifyPlayValues
  * behaviour
*/

#ifndef KAILLERA_CLIENT_H
#define KAILLERA_CLIENT_H

#ifdef _WIN32
#include <windows.h>
#endif

#define KAILLERA_CLIENT_API_VERSION "0.8"

#ifdef KAILLERA_DLL
#define DLLEXP __declspec(dllexport) int WINAPI
#else
#define DLLEXP __declspec(dllimport) int WINAPI
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Structure containing information about the client application and
 * callbacks.
 *
 * This structure is passed to kailleraSetInfos to configure the client.
 */
typedef struct {
  char *appName;  /**< Name of the application (emulator). Max 128 chars. */
  char *gameList; /**< List of available games, separated by NULL chars, ending
                     with double NULL. */

  /**
   * @brief Callback function called when a new game starts.
   *
   * @param game Name of the selected game.
   * @param player Player number (1-8). 0 for spectator.
   * @param numplayers Total number of players in the game.
   * @return int Return value is currently unused.
   */
  int(WINAPI *gameCallback)(char *game, int player, int numplayers);

  /**
   * @brief Callback function called when a chat message is received.
   *
   * @param nick The nickname of the sender.
   * @param text The message text.
   */
  void(WINAPI *chatReceivedCallback)(char *nick, char *text);

  /**
   * @brief Callback function called when a client drops from the game.
   *
   * @param nick The nickname of the dropped client.
   * @param playernb The player number of the dropped client.
   */
  void(WINAPI *clientDroppedCallback)(char *nick, int playernb);

  /**
   * @brief Callback function called when "More infos" is selected for a game.
   *
   * @param gamename The name of the game to show info for.
   */
  void(WINAPI *moreInfosCallback)(char *gamename);
} kailleraInfos;

/**
 * @brief Retrieves the version of the Kaillera client DLL.
 *
 * @param version Pointer to a char[16] buffer to receive the version string.
 * @return int Standard success/error code (usually 0 for success).
 */
DLLEXP kailleraGetVersion(char *version);

/**
 * @brief Initializes the Kaillera client.
 *
 * Call this method when your program starts.
 *
 * @return int Standard success/error code.
 */
DLLEXP kailleraInit();

/**
 * @brief Shuts down the Kaillera client.
 *
 * Call this method when your program ends to clean up resources.
 *
 * @return int Standard success/error code.
 */
DLLEXP kailleraShutdown();

/**
 * @brief Configures the Kaillera client with application info and callbacks.
 *
 * @param infos Pointer to a kailleraInfos structure containing configuration.
 * @return int Standard success/error code.
 */
DLLEXP kailleraSetInfos(kailleraInfos *infos);

/**
 * @brief Opens the Kaillera server selection dialog.
 *
 * This is the main entry point for the user interface.
 *
 * @param parent Handle to the parent window.
 * @return int Standard success/error code.
 */
DLLEXP kailleraSelectServerDialog(HWND parent);

/**
 * @brief Synchronizes input values between players.
 *
 * You must call this method at every frame after retrieving values from input
 * devices. It records/buffers your values and mixes them with other players'
 * values.
 *
 * Ideally, input values should be defined like 1 bit for a given key.
 * The size of values must be the SAME for a given game and kept to a minimum.
 *
 * @param values Pointer to the buffer containing local input values. On return,
 * contains mixed values from all players. Ensure this buffer is large enough
 * for all players (size * 8).
 * @param size Size of ONE player's input values in bytes.
 * @return int Length received or -1 on network error.
 */
DLLEXP kailleraModifyPlayValues(void *values, int size);

/**
 * @brief Sends a chat message during a game.
 *
 * @param text The text message to send.
 * @return int Standard success/error code.
 */
DLLEXP kailleraChatSend(char *text);

/**
 * @brief Ends the current game session.
 *
 * Your emulation thread must call this method when the user stops emulation.
 *
 * @return int Standard success/error code.
 */
DLLEXP kailleraEndGame();

#ifdef __cplusplus
};
#endif

#endif