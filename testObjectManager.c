#include <stdio.h>
#include "ObjectManager.h"

int testsPassed = 0;
int testsFailed = 0;

void testInitPool();
void testDestroyPool();
void testInsertObject();
void testRetrieveObject();
void testAddReference();
void testDropReference();
void testCompact();

void testInitPool()
{

    initPool();
}

void testInsertObject()
{

    printf("\n\n--------------------TESTING INSERT OBJECT FUNCTION--------------------\n\n");

    initPool();

    Ref ref1 = insertObject(1024); // iD is 1
    if (ref1 == 1)
    {
        testsPassed++;
        printf("The object of size \"1024\" was successfully added with iD \"1\"\n");
    }
    else
    {
        testsFailed++;
        printf("Was not added. \n");
    }

    insertObject(1024); // iD 2
    insertObject(1024); // iD 3

    Ref ref4 = insertObject(0); // should not be added

    if (ref4 == NULL_REF)
    {
        testsPassed++;
    }
    else
    {
        testsFailed++;
        printf("Was added even though the size is 0\n");
    }

    destroyPool();
}

void testRetrieveObject()
{
    printf("\n\n--------------------TESTING RETRIEVE OBJECT FUNCTION--------------------\n\n");

    initPool();

    Ref ref1 = insertObject(1024); // iD is 1
    Ref ref2 = insertObject(5120); // iD is 2

    void *pt1 = retrieveObject(ref1);
    if (pt1 != NULL)
    {
        testsPassed++;
        printf("The object has an address in memory as expected.\n");
    }
    else
    {
        testsFailed++;
        printf("Failed to retrieve object.\n");
    }

    void *pt2 = retrieveObject(ref2);
    if (pt2 != NULL)
    {
        testsPassed++;
        printf("The object has an address in memory as expected.\n");
    }
    else
    {
        testsFailed++;
        printf("Failed to retrieve object.\n");
    }

    Ref ref3 = insertObject(0); // no iD. Will print out message
    void *pt3 = retrieveObject(ref3);
    if (pt3 == NULL)
    {
        testsPassed++;
        printf("The size of the object was 0 so it does not have a space in memory.\n");
    }
    else
    {
        testsFailed++;
        printf("Expected null but the object has a space in memory.\n");
    }

    destroyPool();
}

void testAddReference()
{
    printf("\n\n--------------------TESTING ADD REFERENCE FUNCTION--------------------\n\n");

    initPool();

    Ref ref1 = insertObject(1024); // iD 1

    addReference(ref1);  // ref is now 2
    dropReference(ref1); // should now be 1 id function works as expected

    void *pt1 = retrieveObject(ref1);

    if (pt1 != NULL)
    {
        testsPassed++;
        printf("The object still has aa refernce pointing to it.\n");
    }
    else
    {
        testsFailed++;
        printf("Object has been removed from memory. Expected to still be there.\n");
    }

    Ref ref2 = insertObject(0);
    addReference(ref2);
    dropReference(ref2);

    void *pt2 = retrieveObject(ref2);

    if (pt2 == NULL)
    {
        testsPassed++;
        printf("Does not have a reference iD so reference was not added as expcted.\n");
    }
    else
    {
        testsFailed++;
        printf("Object does not have an iD but still has references to it.\n");
    }

    destroyPool();
}

void testDropReference()
{
    printf("\n\n--------------------TESTING DROP REFERENCE FUNCTION--------------------\n\n");

    initPool();

    Ref ref1 = insertObject(1024);

    dropReference(ref1); // expected refCount = 0

    void *pt1 = retrieveObject(ref1);

    if (pt1 == NULL)
    {
        testsPassed++;
        printf("The reference count for this object is 0 as expected. Cannot be retrieved anymore.\n");
    }
    else
    {
        testsFailed++;
        printf("Reference count is 0 but objects still has a pointer address.\n");
    }

    destroyPool();
}

void testCompact()
{
    printf("\n\n--------------------TESTING COMPACT FUNCTION--------------------\n\n");
    // 65536 = 1024*64 add objects of this size 8 times

    // 524288 total space

    Ref ref1 = insertObject(65536); // iD 1
    Ref ref2 = insertObject(65538); // iD 2

    insertObject(393216); // space is full

    Ref ref4 = insertObject(100);

    if (ref4 == NULL_REF)
    {

        testsPassed++;
        printf("The memory is full even after defragmenting. Could not add this object as expected.\n");
    }
    else
    {
        testsFailed++;
        printf("Memory full but object was still added.\n")
    }

    dropReference(ref1);
    dropReference(ref2);

    Ref ref5 = insertObject(1024); // iD 4

    if (ref5 == 4)
    {
        testsPassed++;
        printf("Dereferenced some objects and there is now space to add new objects. Object added and id is %lu\n", ref5);
    }
    else
    {
        testsFailed++;
        printf("Object should have been added as there is now space.\n");
    }
    initPool();
}

int main()
{
    testInsertObject();
    testRetrieveObject();
    testDropReference();
    testAddReference();
    testCompact();

    printf("\nTests Passed: %d\n Tests Failed: %d\n", testsPassed, testsFailed);

    printf("\nPassed %d out of %d tests.\n", testsPassed, testsPassed + testsFailed);

    printf("\n\n----------END OF TESTING----------\n");
}