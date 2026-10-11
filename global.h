#ifndef GLOBAL_H
#define GLOBAL_H

/*-------------------------------------------------------- Includes */

/*--------------------------------------------------------- Defines */

//
// OS-dependent definitions and variables
//
#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
  #define OS_TYPE "windows"
  #define KEY_DELETE 330
  #ifndef _WIN64
    #error "64-bit is required on Windows!"
  #endif
#elif __APPLE__
  #define OS_TYPE "macos"
  #define KEY_DELETE 127
#elif defined(__linux__) || defined(__gnu_linux__)
  #define OS_TYPE "linux"
  #define KEY_DELETE 330
#endif

//
// Common defines
//
#define ENTER_CHAR 13
#define KEY_ESCAPE 27
#define KEY_REPEAT_MORSE 35

#define MM_TRUE 1
#define MM_FALSE 0

#define MM_ACCEPT 0
#define MM_ESCAPE 1
#define MM_REPEAT 2
#define MM_CONTINUE 3

#define MM_WM_RANDOM 0
#define MM_WM_FILE 1
#define MM_WM_PARIS 2

#define MM_SM_PARIS 0
#define MM_SM_REAL 1
#define MM_SM_CODEX 2

#define MM_UTF8_CHAR 0
#define MM_UTF8_INVALID_STARTBYTE 1
#define MM_UTF8_INVALID_CONTBYTE 2
#define MM_UTF8_EOF 3
#define MM_UTF8_WORD 4

#define CG_NONE 0
#define CG_ALL_CHARS 1
#define CG_LETTERS_ONLY 2
#define CG_DIGITS_ONLY 3
#define CG_PUNCT_ONLY 4
#define CG_LETTERS_AND_DIGITS 5
#define CG_LETTERS_AND_PUNCT 6
#define CG_DIGITS_AND_PUNCT 7
#define CG_ENTERED_CHAR_SET 8

#define MM_BPM_MIN 10
#define MM_BPM_MAX 400
#define MM_BPM_TRANSITION 180

#define MM_TONE_MIN 500
#define MM_TONE_MAX 1000

#define MM_CONFIG_FOLDER "/.config/"
#define MM_CONFIG_FILE "mmconfig.ini"
#define MM_RESOURCES_FOLDER "/.config/morsemann/"

#define programVersion "v1.4"

/*-------------------------------------------------------- Typedefs */

typedef unsigned int keyChar;

/*---------------------------------------------------- Const values */

/*------------------------------------------------ Global variables */

/*------------------------------------------------------- Functions */

#endif

