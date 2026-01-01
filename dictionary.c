// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table 
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 26;

// Hash table
node *table[N]; // so basically we are defining here a size of a hash table which will be 26

// unsigned is used to avoid negative number
unsigned int word_count; // to  count how many total words are there
unsigned int hash_value; // to obtain a index number to store the word into hash table

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
   // TODO
   // hashing word to obtain the hash value
   hash_value = hash(word);

   // accessing linked list using that particular hash_value as a index
   // making variable to store that word
   node *current = table[hash_value];

   // travel to the each list of a particular index of a hash table
   while (current != NULL)
   {
         if (strcasecmp(word, current->word) == 0)
         {
            return true;
         }
         current = current->next;
   }
   return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    unsigned long total = 0; // making to store the "sum of the all the characters of the words" so we can divide it by "N"
    for (int i = 0; i < strlen(word); i++)
    {
        total += tolower(word[i]); // it takes the sum  the ASCII value of all the characters in the word
    }
    return total % N; // this is the remainder that we got and we have passed to this number to the hash_value
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
     // open the dictionary file
  FILE *dictionaryFile = fopen(dictionary, "r");
  if (dictionaryFile == NULL)
  {
     printf("Not able to open the dictionary\n");
     return false;
  }

  char word[LENGTH + 1]; // must be declared here also as we cant able to use it at our while loop directly before making an space for it using malloc

  // reading each word from the dictionary file
  while (fscanf(dictionaryFile, "%s", word) != EOF)
  {
    // creating an space or mameroy using malloc
   node *n = malloc(sizeof(node));
   if (n == NULL)
   {
     return false;
   }

   // copying each and every word of the dictionary into the [word , next]
   strcpy(n->word, word);

   // obtaining hash value through hash function and so we get an idea where we have to store that word into the hash tabel
   hash_value = hash(word);

   // setting pointer of the new node to current head of the table
   n->next = table[hash_value];

   // setting the new node back to the head of the list
   table[hash_value] = n;
   word_count++;
  }
  fclose(dictionaryFile);
  return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    // we can access word_count as we have declared it "globally"
    if (word_count > 0)
    {
       return word_count;
    }
    return 0;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    for (int i = 0; i < N; i++)
    {
        node *current = table[i];
        node *temp = table[i];

        while (current != NULL)
        {
            // now pointing my current to the next word
            current = current->next;
            // and then freeing the temp and this process will continue until the current is != NULL
            free(temp);
            temp = current;
        }
    }
    return true;
}
