#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"

int main() {
    SinglyLinkedList<int> sList;
    sList.pushBack(1);
    sList.pushBack(2);
    sList.pushFront(0);
    sList.print();

    DoublyLinkedList<int> dList;
    dList.pushBack(10);
    dList.pushBack(20);
    dList.pushFront(5);
    dList.print();

    return 0;
}
