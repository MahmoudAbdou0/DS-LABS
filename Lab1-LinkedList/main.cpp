#include <iostream>
#include <stdexcept>

/*
Day1 - LinkedList:

	// 1- insert node after given node
        void InsertAfter(int data, int afterData);
        // 2- insert node before given node
	void InsertBefore(int data, int beforeData);
	// 3- get number of nodes
        int GetCount();
        // 4- get data in the given
        4.a- int GetDataByIndex(int index);
        //mylist.GetDataByIndex(0)
        //mylist.GetDataByIndex(1)
        //mylist.GetDataByIndex(2)
        4.b- Overloading Operator for []
        mylist[0]
        mylist[1]
*/

using namespace std;

class Node{
    public:
        Node* Next;
        Node* Prev;
        int Data;

        Node(int Data){
            this->Data=Data;
            this->Next= NULL;
            this->Prev= NULL;
        }
        void setNext(Node* n){
            this->Next = n;
        }
        void setPrev(Node* n){
            this->Prev = n;
        }

        // Need them if attr still private:
//        Node* getNext() { return Next; }
//        Node* getPrev() { return Prev; }
//        int getData() { return Data; }
};

class LinkedList{
    Node* Head;
    Node* Tail;
    int count;

    public:
        LinkedList(){
            this->Head = this->Tail = NULL;
            this->count = 0;
        }

        ~LinkedList() {
            Node* cur = Head;
            while (cur != NULL) {
                Node* next = cur->Next;
                delete cur;
                cur = next;
            }
            Head = Tail = NULL;
            count = 0;
        }

        void add(int data){
            Node* node = new Node(data);
            if(Head == NULL){
                Head = Tail = node;
            }else{
                Tail->Next = node;
                node->Prev=Tail;
                Tail=node;
            }
             this->count += 1;

        }

        // 1- insert node after given node
        void InsertAfter(int data, int afterData){
            Node* refNode = findNode(afterData);
            if(refNode != NULL){
                Node* newNode = new Node(data);

                newNode->Next = refNode->Next;
                newNode->Prev = refNode;

                // check ref is tail
                if(refNode != Tail){
                refNode->Next->Prev = newNode;
                }else {
                    Tail = newNode;
                }
                refNode->Next = newNode;
                this->count += 1;
            }else {
                cout<< "After Data Not Found" << endl;
            }

        }

        // 2- insert node before given node
        void InsertBefore(int data, int beforeData) {
            Node* refNode = findNode(beforeData);
            if (refNode != NULL) {
                Node* newNode = new Node(data);

                newNode->Next = refNode;
                newNode->Prev = refNode->Prev;

                if (refNode != Head)
                    refNode->Prev->Next = newNode;
                else
                    Head = newNode;

                refNode->Prev = newNode;
                this->count += 1;
            } else {
                cout << "Before Data Not Found" << endl;
            }
        }

        // 3- get number of nodes
        int GetCount(){
            return count;
        }

        // 4- get data in the given
        //mylist.GetDataByIndex(0)
        //mylist.GetDataByIndex(1)
        //mylist.GetDataByIndex(2)
        int GetDataByIndex(int index){
            if(index >= count || index < 0){
                cout << "Out of scope" << endl;
                return -1;
            }else {
                Node* cur = Head;
                int curInd=0;
                while(curInd < index){
                    cur = cur->Next;
                    curInd++;
                }
                return cur->Data;
            }
        }


//        4.b- Overloading Operator for []
//        mylist[0]
//        mylist[1]

        int operator[](int i) {
            return GetDataByIndex(i);
        }

        private:
            Node* findNode(int data){
                Node* cur = Head;
                while(cur != NULL){
                    if(cur->Data == data)return cur;
                    cur = cur->Next;
                }
                return NULL;
        }

};

int main() {
    LinkedList mylist;
    mylist.add(10);
    mylist.add(20);
    mylist.add(30);
    mylist.InsertAfter(25, 20);   // 10 20 25 30
    mylist.InsertBefore(5, 10);   // 5 10 20 25 30

    cout << "Count: " << mylist.GetCount() << endl;   // 5
    for (int i = 0; i < mylist.GetCount(); i++)
        cout << mylist[i] << " ";                      // 5 10 20 25 30
    cout << endl;
    return 0;
}
