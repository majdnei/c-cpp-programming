#include "cipher.h"


/// IN THIS FILE, IMPLEMENT EVERY FUNCTION THAT'S DECLARED IN cipher.h.


// See full documentation in header file
void cipher(char s[], int k) {
  for (int i = 0; s[i] != '\0'; i++) {
    if (s[i] >= 'A' && s[i] <= 'Z') {
      int new_pos = (s[i] - 'A' + k) % 26;
      if (new_pos < 0) new_pos += 26;
      s[i] = new_pos + 'A';
    } else if (s[i] >= 'a' && s[i] <= 'z') {
      int new_pos = (s[i] - 'a' + k) % 26;
      if (new_pos < 0) new_pos += 26;
      s[i] = new_pos + 'a';
    }
  }
}



// See full documentation in header file

void decipher(char s[], int k) {
  for (int i = 0; s[i] != '\0'; i++) {
    if (s[i] >= 'A' && s[i] <= 'Z') {
      int new_pos = (s[i] - 'A' - k) % 26;
      if (new_pos < 0) new_pos += 26;
      s[i] = new_pos + 'A';
    } else if (s[i] >= 'a' && s[i] <= 'z') {
      int new_pos = (s[i] - 'a' - k) % 26;
      if (new_pos < 0) new_pos += 26;
      s[i] = new_pos + 'a';
    }
  }
}