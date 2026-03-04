// ***
// *** You MUST modify this file
// ***

#include "shuffle.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// do NOT modify this function
static void printDeck(CardDeck deck)
{
  int ind;
  for (ind = 0; ind < deck.size; ind ++)
    {
      printf("%c ", deck.cards[ind]);
    }
  printf("\n");
}

#ifdef TEST_DIVIDE
// leftDeck and rightDeck are arrays of CardDeck
// This function creates pairs of left and right decks
// Each pair divides the original deck into two non-overlapping decks and
// together they form the original deck.
//
// You can think of the left deck held by the left hand taking some
// cards (at least one) from the top of the original deck.
//
// The right deck is held by the right hand taking some (at least one)
// cards from the bottom of the original deck.
void divide(CardDeck origDeck, CardDeck * leftDeck, CardDeck * rightDeck)
{
  int i;
  for (i = 0; i < origDeck.size - 1; i ++)
    {
      // left deck takes the first i + 1 cards
      leftDeck[i].size = i + 1;
      //leftDeck[i].cards = malloc(leftDeck[i].size * sizeof(char));
      memcpy(leftDeck[i].cards, origDeck.cards, leftDeck[i].size);

      // right deck takes the remaining cards
      rightDeck[i].size = origDeck.size - leftDeck[i].size;
      //rightDeck[i].cards = malloc(rightDeck[i].size * sizeof(char));
      memcpy(rightDeck[i].cards, origDeck.cards + leftDeck[i].size, rightDeck[i].size);
    }
}
#endif

#ifdef TEST_INTERLEAVE

void interleaveHelper(CardDeck leftDeck, CardDeck rightDeck, char * buffer, int pos, int total)
{
if (leftDeck.size == 0)
    {
      memcpy(buffer + pos, rightDeck.cards, rightDeck.size * sizeof(char));
      CardDeck result;
      //result.cards = buffer;
      result.size = total;
      memcpy(result.cards, buffer, total);
      printDeck(result);
      return;
    }
  
  if (rightDeck.size == 0)
    {
      memcpy(buffer + pos, leftDeck.cards, leftDeck.size * sizeof(char));
      CardDeck result;
      //result.cards = buffer;

      result.size = total;
      memcpy(result.cards, buffer, total);
      printDeck(result);
      return;
    }

    buffer[pos] = leftDeck.cards[0];
    CardDeck newLeftDeck;
    //newLeftDeck.cards = leftDeck.cards + 1;
    newLeftDeck.size = leftDeck.size - 1;
    memcpy(newLeftDeck.cards, leftDeck.cards + 1, newLeftDeck.size * sizeof(char));
    interleaveHelper(newLeftDeck, rightDeck, buffer, pos + 1, total);

    buffer[pos] = rightDeck.cards[0];
    CardDeck newRightDeck;
    //newRightDeck.cards = rightDeck.cards + 1;
    newRightDeck.size = rightDeck.size - 1;
    memcpy(newRightDeck.cards, rightDeck.cards + 1, newRightDeck.size * sizeof(char));
    interleaveHelper(leftDeck, newRightDeck, buffer, pos + 1, total);
  }
// Interleave two decks to generate all possible results.
//
// If the leftDeck is {'A'} and the right deck is {'2', '3'}, this
// function prints
// A 2 3
// 2 A 3
// 2 3 A
//
// If the leftDeck is {'A', '2'} and the right deck is {'3', '4'}, this
// function prints 
// 3 4 A 2
// 3 A 4 2
// A 3 4 2 
// 3 A 2 4 
// A 3 2 4 
// A 2 3 4 
//
// Please notice the space does not matter because grading will use
// diff -w
//
// How to generate all possible interleaves?
// Understand that a card at a particular position can come from
// either left or right (two options). The following uses left for
// explanation but it is equally applicable to the right.
//
// After taking one card from the left deck, the left deck has one
// fewer card. Now, the problem is the same as the earlier problem
// (thus, this problem can be solved by using recursion), excecpt one
// left card has been taken. Again, the next card can come from left
// or right.
//
// This process continues until either the left deck or the right deck
// runs out of cards. The remaining cards are added to the result.
// 
// It is very likely that you want to create a "helper" function that
// can keep track of some more arguments.  If you create a helper
// function, please keep it inside #ifdef TEST_INTERLEAVE and #endif
// so that the function can be removed for grading other parts of the
// program.
void interleave(CardDeck leftDeck, CardDeck rightDeck)
{
  int  total = leftDeck.size + rightDeck.size;
  char * buffer = malloc(total * sizeof(char));
  interleaveHelper(leftDeck, rightDeck, buffer, 0, total);
  free(buffer);
}
#endif

#ifdef TEST_SHUFFLE
// The shuffle function has the following steps:
void shuffle(CardDeck origDeck)
{
  int k = origDeck.size;
  int numDivisions = k - 1;

  CardDeck * leftDecks = malloc(numDivisions * sizeof(CardDeck));
  CardDeck * rightDecks = malloc(numDivisions * sizeof(CardDeck));

  divide(origDeck, leftDecks, rightDecks);
  int i;

  for (i = 0; i < numDivisions; i++) {
    interleave(leftDecks[i], rightDecks[i]);
  }

  /*for (int i = 0; i < numDivisions; i++) {
    free(leftDecks[i].cards);
    free(rightDecks[i].cards);
  }*/

  free(leftDecks);
  free(rightDecks);
}
// 1. calculate the number of possible left and right decks. It is
// the number of cards - 1 because the left deck may have 1, 2,...,
// #cards - 1 cards.
//
// 2. allocate memory to store these possible pairs of left and right
// decks.
//
// 3. send each pair to the interleave function
//
// 4. release allocated memory
//
#endif
