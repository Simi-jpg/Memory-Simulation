#include "ObjectManager.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

void compact();
static uchar *BUFFER_1[MEMORY_SIZE];
static uchar *BUFFER_2[MEMORY_SIZE];
static Ref iDCount;       // increase after each insert
static ulong freePointer; // number will be our used memory in the buffer
typedef struct NODE Node;
typedef struct LIST List;

typedef enum BOOL
{
    INACTIVE, // 0
    ACTIVE    // 1
} Bool;

// to switch between buffer arrays being active and inactive
Bool buffer1;
Bool buffer2;

struct NODE
{
    Ref iD;
    ulong size;
    void *refCount;
    ulong offSet; // where the object starts from in the buffer

    Node *next;
};

struct LIST
{
    Node *first;
    int numObj;
};

List *list;
// node functions
Node *makeNode(ulong);
void destroyNode(Node *);
void ckeckNode(Node *);

Node *makeNode(ulong size)
{
    assert(size >= 0);

    Node *newNode = malloc(sizeof(Node));
    assert(newNode != NULL);

    if (newNode != NULL)
    {
        newNode->next = NULL;
        newNode->iD = iDCount++;
        newNode->size = size;
        newNode->offSet = freePointer;
        newNode->refCount = 1;
    }

    checkNode(newNode);
    return newNode;
}

void destroyNode(Node *node)
{
    checkNode(node);
    free(node);
}

void checkNode(Node *node)
{
    assert(node != NULL);
}

// list functions
List *createList();
void destroyList(List *);
void checkList(List *);
void addObject(List *, ulong);
void removeObject(List *, Ref);

List *createList()
{
    List *newList = malloc(sizeof(List));
    assert(newList != NULL);

    if (newList != NULL)
    {
        newList->first = NULL;
        newNode->numObj = 0;
    }

    checkList(newList);
    return newList;
}

void destroyList(List *list)
{
    checkList(list);
    Node *prev;
    Node *curr = list->first;

    while (curr != NULL)
    {
        prev = curr;
        curr = curr->next;

        destroyNode(prev);
    }

    free(list);
}

void checkList(List *list)
{
    assert(list != NULL);
    Node *curr = list->first;
    int count = 0;

    while (curr != NULL)
    {
        checkNode(curr);
        curr = curr->next;
        count++;
    }

    assert(count == list->numObj);
    assert(list->objNum >= 0);
}

void addObject(Node *node)
{
    assert(node != NULL);

    if (node != NULL)
    {
        node->next = list->first;
        list->first = node;

        list->numObj++;
    }

    checkList(list);
}

void removeObject(Ref iD)
{

    Node *prev;
    Node *curr = list->first;

    if (list->first->iD == iD)
    {
        list->first = list->first->next;
    }
    else
    {
        while (curr != NULL)
        {
            if (curr->iD == iD)
            {
                prev->next = curr->next;
                list->numObj--;
            }
            else
            {
                prev = curr;
                curr = curr->next;
            }
        }
    }

    checkList(list);
}

// ObjectManager functions
void initPool()
{
    iDCount = 1;
    freePointer = 0;
    buffer1 = ACTIVE;
    buffer2 = INACTIVE;
    list = createList();
    checkList(list);
}

void destroyPool()
{

    freePointer = 0;
    iDCount = 0;
    buffer1 = INACTIVE;
    buffer2 = INACTIVE;
    destroyList(list);
}

Ref insertObject(ulong size)
{
    assert(size >= 0);
    Ref ref = NULL_REF;

    if (freePointer + size <= MEMORY_SIZE)
    {
        freePointer += size;

        if (size != 0)
        {
            Node *newNode = makeNode(size);

            ref = newNode->iD;

            addObject(newNode);
        }
        else
        {
            printf("Did not allocate any space as the size of your object is 0\n");
        }
    }
    else
    {
        compact(); // defragment
        if (freePointer + size <= MEMORY_SIZE)
        {
            freePointer += size;
            if (size != 0)
            {
                Node *newNode = makeNode(size); // make a new node

                ref = newNode->iD;

                addNode(newNode);
            }
            else
            {
                printf("Did not allocate any space as the size of your object is 0\n");
            }
        }

        else
        {
            printf("\nNo space to add your object. Reference iD is: %d\n", NULL_REF);
        }
    }

    return ref;
}

void *retrieveObject(Ref ref)
{
    assert(ref >= 0);
    assert(ref <= iDCount);

    void *pt = NULL;

    if (ref > 0 && ref <= iDCount)
    {
        Node *curr = list->first;

        while (curr != NULL)
        {
            if (curr->iD == ref)
            {
                if (buffer1)
                {
                    pt = &BUFFER_1[curr->offSet];
                }
                else
                {
                    pt = &BUFFER_2[curr->offSet];
                }
            }
        }
    } // return NULL otherwise because we do not have that iD
    return pt;
}

void addReference(Ref ref)
{
    assert(ref >= 0);
    assert(ref <= iDCount);

    Node *curr = list->first;

    while (curr != NULL)
    {
        if (curr->iD == ref)
        {
            curr->iD++;
            curr = NULL;
        }
        else
        {
            curr = curr->next;
        }
    }
}

void dropReference(Ref ref)
{
    assert(ref >= 0);
    assert(ref <= iDCount);

    Node *curr = list->first;
    Node *prev;

    while (curr != NULL)
    {
        if (curr->iD == ref)
        {
            curr->refCount--;
            if (curr->refCount == 0)
            { // should remove from the linked list
                removeObject(curr->iD);
            }
            curr = NULL;
        }
        else
        {
            curr = curr->next;
        }
    }
}

void dumpPool()
{
    Node *curr = list->head;
    while (curr != NULL)
    {

        fprintf(stdout, "iD: %lu, Size: %zu, RefCount: %lu, Position: %lu\n",
                curr->iD, curr->size, curr->refCount, curr->offSet);

        fprintf(stdout, "\n\n");

        curr = curr->next;
    }
}

// only change will be the offSet
// move all the objects between the buffers
void compact()
{
    Node *curr = list->first; // list has already gotten rid of the objects with 0 reference pointers
    ulong newPointer = 0;
    ulong currSpace = freePointer;

    if (buffer1)
    { // is equal to 1

        while (curr != NULL)
        {

            for (int i = curr->offSet; i < curr->size; i++)
            {
                BUFFER_2[newPointer] = BUFFER_1[i];
            }

            curr->offSet = newPointer; // update the starting point of the object
            newPointer += curr->size;  // newPointer starts from offSet + size;

            curr = curr->next;
        }

        freePointer = newPointer;
        buffer1 = INACTIVE;
        buffer2 = ACTIVE;
    }
    else
    {
        while (curr != NULL)
        {
            for (int i = curr->offSet; i < curr->size; i++)
            {
                BUFFER_1[newPointer] = BUFFER_2[i];
            }

            curr->offSet = newPointer;
            newPointer += curr->size;

            curr = curr->next;
        }

        freePointer = newPointer;
        buffer1 = ACTIVE;
        buffer2 = INACTIVE;
    }

    printf("\nGarbage collector statistics:\n");
    printf("Objects: %d\tBytes in use: %lu\tFreed: %lu", list->numObj, freePointer, currSpace - freePointer);
}