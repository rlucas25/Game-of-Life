#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>


/**
 * @brief Displays a custom error message to the user
 * 
 * @details The message is displayed in a red tone
 * @param message Pointer to the message to be displayed
 */
void error_msg(const char *message);


/**
 * @brief Displays a custom success message to the user
 * 
 * @details The message is displayed in a green tone
 * @param message Pointer to the message to be displayed
 */
void success_msg(const char *message);


/**
 * @brief Performs memory allocation and verifies whether the allocation
 *        was done properly
 * 
 * @param nbytes number of bytes to be allocated in the process
 */
void *mallocSafe(size_t nbytes);
