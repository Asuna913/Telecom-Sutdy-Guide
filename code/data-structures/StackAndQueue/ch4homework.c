#include <stdio.h>
#include <stdbool.h>

#define MAXSIZE 100
typedef int ElemType;

typedef struct {
    ElemType data[MAXSIZE];
    int top1;   // Stack 1 grows upward from 0 (initially -1)
    int top2;   // Stack 2 grows downward from MAXSIZE - 1 (initially MAXSIZE)
} TwoStacks;

/* Initialize both stacks to empty */
void init(TwoStacks *s) {
    s->top1 = -1;
    s->top2 = MAXSIZE;
}

/* Full iff every slot in the array is used */
bool isFull(const TwoStacks *s) {
    return s->top1 + 1 == s->top2;
}

/* Check if stack 1 (si == 1) or stack 2 (si == 2) is empty */
bool isEmpty(const TwoStacks *s, int si) {
    if (si == 1) return s->top1 == -1;
    if (si == 2) return s->top2 == MAXSIZE;
    return true;
}

/* Push element x onto stack si (1 or 2). Returns false on overflow. */
bool push(TwoStacks *s, int si, ElemType x) {
    if (isFull(s)) {
        return false; // Overflow: all MAXSIZE slots are used
    }
    if (si == 1) {
        s->data[++s->top1] = x;
        return true;
    } else if (si == 2) {
        s->data[--s->top2] = x;
        return true;
    }
    return false; // Invalid stack id
}

/* Pop element from stack si (1 or 2) into *x. Returns false on underflow. */
bool pop(TwoStacks *s, int si, ElemType *x) {
    if (si == 1) {
        if (s->top1 == -1) return false; // Underflow
        *x = s->data[s->top1--];
        return true;
    } else if (si == 2) {
        if (s->top2 == MAXSIZE) return false; // Underflow
        *x = s->data[s->top2++];
        return true;
    }
    return false; // Invalid stack id
}

/* Peek top element of stack si (1 or 2) without removing it */
bool peek(const TwoStacks *s, int si, ElemType *x) {
    if (si == 1) {
        if (s->top1 == -1) return false;
        *x = s->data[s->top1];
        return true;
    } else if (si == 2) {
        if (s->top2 == MAXSIZE) return false;
        *x = s->data[s->top2];
        return true;
    }
    return false;
}