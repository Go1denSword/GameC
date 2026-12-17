
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DELTA 200
#define STRIDE 2

/* Time delay in milliseconds */
void nextFrame(int waitTimeMs)
{
    struct timespec ts;

    ts.tv_sec = waitTimeMs / 1000;
    ts.tv_nsec = (waitTimeMs % 1000) * 1000000L;

    nanosleep(&ts, NULL);
}

/* Clear terminal screen */
void clearScreen(int waitTimeMs)
{
    nextFrame(waitTimeMs);
    printf("\033[2J\033[H");
    fflush(stdout);
}

/* Cat structure */
typedef struct
{
    int startPos;
    int endPos;
} Cat;

/* Calculate next position */
int findPoseNext(int currPos, int stride)
{
    return ((currPos - stride) > 0)
           ? currPos - stride
           : currPos;
}

/* Print ASCII art with horizontal padding */
void placement(int pos, const char *look[])
{
    int i;

    for (i = 0; look[i] != NULL; i++)
    {
        printf("%*s%s\n", pos, "", look[i]);
    }

    printf("\n");
}

/* Playing pose 1 */
int run1(int pos)
{
    const char *look[] =
    {
        " /\\_/\\\\",
        "( o.o )",
        " > ^ <",
        "  /|\\",
        " / | \\     .--.",
        "   |      (    )",
        "          (____)",
        NULL
    };

    placement(pos, look);

    return findPoseNext(pos, STRIDE);
}

/* Playing pose 2 */
int run2(int pos)
{
    const char *look[] =
    {
        " /\\_/\\\\",
        "( o.o )",
        " > ^ <",
        "  /|\\",
        " / | \\       .--.",
        "   |        (    )",
        "           (____)",
        NULL
    };

    placement(pos, look);

    return findPoseNext(pos, STRIDE);
}

/* Playing pose 3 */
int run3(int pos)
{
    const char *look[] =
    {
        " /\\_/\\\\",
        "( o.o )",
        " > ^ <",
        "  /|\\",
        " / | \\          .--.",
        "   |           (    )",
        "              (____)",
        NULL
    };

    placement(pos, look);

    return findPoseNext(pos, STRIDE);
}

/* Check whether cat is dead */
int isDead(Cat *cat)
{
    return 0;
}

/* Cat animation */
void running(Cat *cat, int startPos, int till)
{
    int nextPos = startPos;
    int i;

    for (i = 0; i < till; i++)
    {
        clearScreen(DELTA);
        run1(nextPos);

        clearScreen(DELTA);
        nextPos = findPoseNext(nextPos, STRIDE);
        run2(nextPos);

        clearScreen(DELTA);
        nextPos = findPoseNext(nextPos, STRIDE);
        run3(nextPos);
    }
}

/* Main function */
int main(void)
{
    Cat kitty;

    clearScreen(0);

    running(&kitty, 100, 100);

    return 0;
}
