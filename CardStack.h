#ifndef CARDSTACK_H
#define CARDSTACK_H

#include <stdexcept>

//debugging/exception when there is an empty stack
//sample message: "execution fault: attempted pop operaiton on an empty cardstack"
class EmptyDeckException : public std::runtime_error {
public:
    explicit EmptyDeckException(const char* message) : std::runtime_error(message) {}
};

//setting the card type such as hearts, ace, spade, clover
struct Card {
    const char* suit; //heart, spades, etc
    const char* rankName; //Ace, jack,
    int points; //numerical vlaue assigned to the card 
};

//each card is assigned with actual payload and a pointer pointing to the node physically underneath it in the stack
struct Node {
    Card card; //payload data
    Node* next; //pointer referencing the node beneath this one in the stack
};

//topNode points to the top of the card stack 
//elementcount is estblished to track the stack's size in O(1) constant time 
class CardStack {
private:
    Node* topNode;
    int elementCount;

    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }

//intializes empty stack 
//set the topNode to nullptr and the count starts at 0
//destructor was used to delete the data inside to tnode to prevent RAM overload
public:
    CardStack() : topNode(nullptr), elementCount(0) {}

    ~CardStack() {
        clear();
    }

    bool isEmpty() const {
        return topNode == nullptr;
    }

    int size() const {
        return elementCount;
    }

    // O(1) Constant-time Push
    void push(Card c) {
        Node* newNode = new Node; //allocate memory
        newNode->card = c; //set the data
        newNode->next = topNode; //link new node to the old top 
        topNode = newNode; //update top to be the new node 
        elementCount++; //count
    }

    Card pop() {
        if (isEmpty()) { //debugging + exception 
            throw EmptyDeckException("Execution Fault: Attempted pop operation on an empty CardStack."); 
        }
        Node* temp = topNode; //keep track of the node to delete
        Card poppedCard = temp->card; //save the card data to return it 
        topNode = topNode->next; //move the top pointer down one level 
        delete temp; //free the memory of the old top node
        elementCount--;
        return poppedCard; //return the saved card data 
    }
};

#endif
