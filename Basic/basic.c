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

/* Dog structure */
typedef struct
{
    int startPos;
    int endPos;
} Dog;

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

/* Running pose 1 */
int run1(int pos)
{
    const char *look[] =
    {
        "   __",
        "o-''|\\____/)=",
        " \\_/|_)     )",
        "    \\   __  \\",
        "    (_\\    (_\\",
        NULL
    };

    placement(pos, look);

    return findPoseNext(pos, STRIDE);
}

/* Running pose 2 */
int run2(int pos)
{
    const char *look[] =
    {
        "   __",
        "o-''|\\_____/)=",
        " \\_/|_)     )",
        "   |   __  |",
        "   (_|   (_|",
        NULL
    };

    placement(pos, look);

    return findPoseNext(pos, STRIDE);
}

/* Running pose 3 */
int run3(int pos)
{
    const char *look[] =
    {
        "   __",
        "o-''|\\_____/)=",
        " \\_/|_)     )",
        "   /   __  /",
        "  (_/   (_/",
        NULL
    };

    placement(pos, look);

    return findPoseNext(pos, STRIDE);
}

/* Check whether dog is dead */
int isDead(Dog *dog)
{
    return 0;
}

/* Dog running animation */
void running(Dog *dog, int startPos, int till)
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
    Dog woof;

    clearScreen(0);

    running(&woof, 100, 100);

    return 0;
}