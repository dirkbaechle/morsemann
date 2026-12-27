
/*-------------------------------------------------------- Includes */

#include "mmword.h"
#include "utf8file.h"

#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <set>
#include <map>
#include <deque>

using std::string;
using std::vector;
using std::set;
using std::map;
using std::deque;

/*--------------------------------------------------------- Defines */

/*-------------------------------------------------------- Typedefs */

/*---------------------------------------------------- Const values */

/*------------------------------------------------ Global variables */

/** Auswahl der Zeichenmenge (1-8) */
int selectedCharGroup = CG_ALL_CHARS;
/** Art der Wortgruppen (0=fest, 1=variabel) */
int variableWords = 0;
/** Länge der festen Wortgruppen */
int fixedWordLength = 5;
/** Bestätigung/Abfrage der einzelnen Wörter? (0=nein, 1=ja) */
int confirmWords = 0;
/** Werden Fehler pro Wort gezählt? (0=nein jeder Buchstabe einzeln, 1=ja) */
int countErrorsPerWord = MM_TRUE;
/** Zeichenmenge als String (Auswahl Zeichenmenge = 8) */
string charSet;
/** Länge des Zeichenmenge-Strings */
int charSetLength = 0;
/** Array mit den Strings für die Zeichenauswahl */
string groupString[8] = {"Alle Zeichen",
			   "Nur Buchstaben",
			   "Nur Zahlen",
			   "Nur Sonderzeichen",
			   "Buchstaben und Zahlen",
			   "Buchstaben und Sonderzeichen",
			   "Zahlen und Sonderzeichen",
			   "Zeichen eingeben"};

/** Modus für das Erzeugen neuer Wörter. (0=zufällig, 1=aus Datei, 2=PARIS)*/
int wordMode = MM_WM_RANDOM;
/** Name der aktuellen Datei, aus der neue Wörter entnommen werden sollen. */
string fileName;
/** Der volle (aufgelöste) Pfad auf die aktuelle Datei, aus der neue Wörter entnommen werden sollen. */
string filePath;
/** Enthält die Datei einzelne Worte pro Zeile, die zufällig ausgegeben werden
 * sollen, oder ist es ein Text der zusammenhängend gegeben wird (0=nein/text, 1=ja/zufällig)?
 */
int fileWordsRandom = MM_TRUE;
/** Position within the currently set file (counted per word). */
unsigned long int filePosition = 0;
/** Sollen bei der Augabe aus einer Datei alle bekannten Zeichen gegeben werden,
 * oder nur die DTP-relevanten (0=nein/dtp, 1=ja/alle)?
 */
int fileWordsExtendedCharset = MM_FALSE;
/** Worte die aus der gegebenen Datei gelesen wurden und zufällig
 * ausgegeben werden sollen.
 */
vector<string> randomWords;
set<string> randomWordsSet;

/** Die Worte des gesamten auszugebenden Textes, vorab generiert beim Starten
 * der Ausgabe...
 */
deque<string> morseText;

/*--------------------------------------------------- Functions */

/** Erzeugt eine Zufallszahl im Bereich von 0 bis \a maxNumber minus
1.
@param maxNumber Anzahl der möglichen Zufallszahlen
@return Die Zufallszahl
*/
int mmRandom(int maxNumber)
{
  return ((int) (maxNumber*1.0*random()/(RAND_MAX+1.0)));
}

/** Ermittelt den zugehörigen ANSI/ASCII-Kode des Zeichens mit
der ID \a letterID.
@param letterID ID des Zeichens
@return ANSI/ASCII-Kode des Zeichens
*/
char mapToChar(int letterID)
{
  if ((letterID > 0) && (letterID < 27))
    return ((char) letterID+96);
  if ((letterID > 26) && (letterID < 37))
    return ((char) letterID+21);
  if (letterID == 37)
    return ((char) 44);
  if (letterID == 38)
    return ((char) 46);
  if (letterID == 39)
    return ((char) 63);
  if (letterID == 40)
    return ((char) 47);
  if (letterID == 41)
    return ((char) 61);

  return(0);
}

/** Bestimmt durch Zufall das nächste Zeichen aus dem eingegebenen String.
@return Zeichen
*/
char charSetRandom(void)
{
  return charSet[mmRandom(charSetLength)];
}

/** Bestimmt durch Zufall das nächste Zeichen.
@return Zeichen
*/
char signRandom(void)
{
  switch (selectedCharGroup)
  {
     case CG_ALL_CHARS: return(mapToChar(mmRandom(41)+1));
     case CG_LETTERS_ONLY: return(mapToChar(mmRandom(26)+1));
     case CG_DIGITS_ONLY: return(mapToChar(mmRandom(10)+27));
     case CG_PUNCT_ONLY: return(mapToChar(mmRandom(5)+37));
     case CG_LETTERS_AND_DIGITS: return(mapToChar(mmRandom(36)+1));
     case CG_LETTERS_AND_PUNCT: if (mmRandom(2) == 0)
	     {
	       return(mapToChar(mmRandom(26)+1));
	     }
	     else
	     {
	       return(mapToChar(mmRandom(5)+37));
	     }
     case CG_DIGITS_AND_PUNCT: return(mmRandom(15)+27);
     default: return(charSetRandom());
  }

  return(0);
}

/** Vergleicht die beiden Strings und liefert die Anzahl
der gemachten Fehler zurück.
@param userWord Eingabe des Benutzers
@param lastWord Das richtige Wort
@return Anzahl der gemachten Fehler
*/
int compareStrings(const string &userWord, const string &lastWord)
{
  size_t pos = 0;
  int errors = 0;

  if (countErrorsPerWord)
  {
    // Ist das gesamte Wort richtig?
    if (userWord.compare(lastWord) != 0)
    {
      errors = 1;
    }
  }
  else
  {
    // Fehler pro Buchstabe zählen
    while ((pos < userWord.size()) && (pos < lastWord.size()))
    {
      if (userWord[pos] != lastWord[pos])
      {
        ++errors;
      }
      ++pos;
    };

    /* Sind noch Zeichen übrig? */
    if (pos < lastWord.size())
    {
      errors += lastWord.size() - pos;
    }
    else if (pos < userWord.size())
    {
      errors += userWord.size() - pos;
    }
  }
  return errors;
}

/** Erzeugt das nächste Wort, basierend auf den aktuell gewählten
Einstellungen (Wortlänge, Zeichenmenge usw.) und liefert dieses
als String zurück. 
*/
string generateNextWord(int &error)
{
  string word;

  error = MM_UTF8_WORD;
  if (wordMode == MM_WM_PARIS)
    return string("paris");

  if (MM_WM_FILE == wordMode)
  {
    if (MM_TRUE == fileWordsRandom)
    {
      return randomWords[mmRandom(randomWords.size())];
    }
    else
    {
      ++filePosition;
      return readUtf8WordFromOpenFile(error);
    }
  }

  int wordLength = fixedWordLength;
  int charCount = 0;

  if (variableWords == MM_TRUE)
    wordLength = mmRandom(6) + 3;

  do
  {
    char c = signRandom();
    // Implementierung der Rule D.2.1.1
    // "Identical characters next to each other will not be sent more than twice, e.g. SSGHH, 78831"
    // (siehe https://www.iaru-r1.org/about-us/committees-and-working-groups/hst/hst-rules/)
    if ((variableWords == MM_FALSE) &&
        (fixedWordLength == 5) &&
        (selectedCharGroup != CG_ENTERED_CHAR_SET))
    {
      if ((charCount > 1) &&
          (word[charCount - 1] == c) &&
          (word[charCount - 2] == c))
      {
        continue;
      }
    }
    word += c;
    ++charCount;

  } while (charCount < wordLength);

  return word;
}

/** Öffnet vor der Ausgabe der Morsezeichen die Eingabedatei
 * im UTF8-Format, falls ein Dateiname angegeben wurde.
 * Im Random-Modus werden alle Worte aus der Datei in einen
 * vector<string> gelesen aus dem dann zufällig Worte ausgewählt
 * werden. Im Text-Modus werden die einzelnen Worte sequenziell
 * ausgegeben bis die maximale Zeichenanzahl oder das Ende der
 * Datei erreicht ist.
 */
void prepareWordFile()
{
  if (MM_WM_FILE == wordMode)
  {
    int error;
    string word;
    if (MM_FALSE == fileWordsRandom)
    {
      openUtf8File();
      if (filePosition > 0)
      {
        // try to fast-forward the file
        unsigned long readWords = 0;

        do
        {
          word = readUtf8WordFromOpenFile(error);
          if (error == MM_UTF8_EOF)
          {
            filePosition = 0;
            closeUtf8File();
            openUtf8File();
            break;
          }
          ++readWords;
        } while (readWords < filePosition);
      }
    }
    else
    {
      openUtf8File();
      randomWords.clear();
      randomWordsSet.clear();
      do
      {
        word = readUtf8WordFromOpenFileVerbatim(error);
        if ((error != MM_UTF8_EOF) && (word.size() > 0))
        {
          if (randomWordsSet.find(word) == randomWordsSet.end())
          {
            // neues Wort
            randomWordsSet.insert(word);
            randomWords.push_back(word);
          }
        }
      } while (error != MM_UTF8_EOF);
      closeUtf8File();
    }
  }
}

/** Schließt nach der Ausgabe der Morsezeichen
 * die ggf. noch geöffnete Eingabedatei.
 */
void releaseWordFile()
{
  if ((MM_WM_FILE == wordMode) &&
      (MM_FALSE == fileWordsRandom))
  {
    closeUtf8File();
  }
  randomWords.clear();
  randomWordsSet.clear();
}

void mmwlSetCountErrorsPerWord(int countWords)
{
  countErrorsPerWord = countWords;
}

int mmwlGetCountErrorsPerWord()
{
  return countErrorsPerWord;
}

/** Anzahl der Elemente pro Zeichen, wird benutzt für die
 * Ermittlung der Gebegeschwindigkeit in REAL marks (HST)
 */
const map<int, int> cwElements = {
{97, 5},   // a 1+1+3
{98, 9},   // b 3+3*(1+1)
{99, 11},  // c 2*(3+1+1)+1
{100, 7},  // d 3+2*(1+1)
{101, 1},  // e 1
{102, 9},  // f 2*(1+1)+3+1+1
{103, 9},  // g 2*(3+1)+1
{104, 7},  // h 3*(1+1)+1
{105, 3},  // i 1+1+1
{106, 13}, // j 1+3*(3+1)
{107, 9},  // k 2*(3+1)+1
{108, 9},  // l 3*(1+1)+3
{109, 7},  // m 2*3+1
{110, 5},  // n 3+1+1
{111, 11}, // o 3*3+2
{112, 11}, // p 2*(3+1)+1+1+1
{113, 13}, // q 3*(3+1)+1
{114, 7},  // r 3+2*(1+1)
{115, 5},  // s 3+2
{116, 3},  // t 3
{117, 7},  // u 2*(1+1)+3
{118, 9},  // v 3*(1+1)+3
{119, 9},  // w 1+2*(3+1)
{120, 11}, // x 2*(3+1)+3
{121, 13}, // y 3*(3+1)+1
{122, 11}, // z 2*(3+1)+3
{48, 19},  // 0 4*(3+1)+3
{49, 17},  // 1 1+4*(3+1)
{50, 15},  // 2 3+3*(3+1)
{51, 13},  // 3 5+2*(3+1)
{52, 11},  // 4 7+1*(3+1)
{53, 9},   // 5 1+4*(1+1)
{54, 11},  // 6 3+4*(1+1)
{55, 13},  // 7 7+3*(1+1)
{56, 15},  // 8 2*(3+1)+3+2*(1+1)
{57, 17},  // 9 3*(3+1)+3+1+1
// Satzzeichen
{44, 19},  // , 4*(3+1)+3
{46, 17},  // . 3*(1+1+3)+2
{63, 15},  // ? 4*(1+1)+3+1+3
{47, 13},  // / 2*(3+1+1)+3
{61, 13},  // = 3+3*(1+1)+1+3
// Start der Zeichen die wir normalerweise nicht im Morsetext ausgeben
{33, 19},  // ! 2*(3+1+1)+1+2*(1+3)
{34, 15},  // " 2*(1+1+3+1+1)+1
{36, 17},  // $ 5*(1+1)+3+1+3
{39, 19},  // ' 1+4*(3+1)+1+1
{40, 15},  // ( 2*(1+1+3)+1+3+1
{41, 19},  // ) 2*(1+1+3)+1+2*(1+3)
{43, 13},  // + 2*(1+1+3)+1+1+1
{45, 15},  // - 3+4*(1+1)+1+3
{58, 17},  // : 3*(3+1)+2*(1+1)+1
{59, 17},  // ; 3*(3+1+1)+2
{64, 17},  // @ 3*(3+1+1)+2
{96, 23}}; // ` 1+5*(1+3)+1+1

/** Füllt den internen Buffer an Worten für die Morseausgabe (siehe auch outputMorseCode
 * in morsemann.cpp.
 */
void pregenerateMorseText(unsigned long int chars,
                          int countCharsInFileMode)
{
  morseText.clear();

  unsigned long int currentLength = 0;
  string lastWord;
  int wordError = MM_UTF8_WORD;

  prepareWordFile();

  lastWord = generateNextWord(wordError);
  currentLength += lastWord.size();

  do
  {
    morseText.push_back(lastWord);

    lastWord = generateNextWord(wordError);
    currentLength += lastWord.size();

  } while (((currentLength <= chars) ||
            ((MM_WM_FILE == wordMode) &&
             (MM_FALSE == countCharsInFileMode))) && 
           (wordError != MM_UTF8_EOF));

  releaseWordFile();
}

/** Liefert das nächste Wort aus dem internen Buffer (pregenerated) zurück.
*/
string getNextWord(int &error)
{
  error = MM_UTF8_WORD;
  if (wordMode == MM_WM_PARIS)
    return string("paris");

  if (morseText.empty())
  {
    error = MM_UTF8_EOF;
    return "";
  }

  string word = morseText.front();
  morseText.pop_front();

  return word;
}

/** Liefert die Anzahl an restlichen Zeichen (chars) für den internen
 * Buffer an Worten für die Morseausgabe zurück. Liefert zusätzlich in
 * \a words die restliche Anzahl von Worten, sowie in \a elements die
 * Anzahl der Morseelemente. Letztere wird benötigt für die Berechnung
 * der Zeichenlängen bei REAL-Geschwindigkeit (Marks/min, siehe
 * auch updateBpm)
 */
unsigned long int morseTextLength(unsigned long int &words,
                                  unsigned long int &elements)
{
  words = 0;
  elements = 0;
  if (morseText.empty())
  {
    // Fallback auf PARIS Geschwindigkeit...verhindert Division-Durch-Null Fehler.
    elements = 50;
    return 5;
  }
  unsigned int chars = 0;
  for (string w : morseText)
  {
    if (w.empty())
      continue;

    if (words >= 1)
    {
      elements += 7;
    }
    chars += w.size();
    for (char c : w)
    {
      map<int, int>::const_iterator c_it = cwElements.find(c);
      if (c_it == cwElements.end())
      {
        continue;
      }

      elements += c_it->second;
    }
    // Abstand zwischen den Buchstaben des Wortes
    elements += (w.size() - 1) * 3;

    words += 1;
  }

  if ((elements == 0) ||
      (chars == 0))
  {
    // Fallback auf PARIS Geschwindigkeit...verhindert Division-Durch-Null Fehler.
    elements = 50;
    return 5;
  }

  return chars;
}                                  
