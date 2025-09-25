#pragma once
#include <iostream>;

struct Commit {

    int hash;

    std::string message;

    Commit* next;




    Commit(int h, const std::string& msg) : hash(h), message(msg), next(nullptr) {}

};

class CommitHistory {

private:

    Commit* head;




public:

    CommitHistory() : head(nullptr) {}




    void commit(const std::string& message); // append

    void log() const;// display all

    void gitShow(const int hash);

    void reset(); // Delete last commit

    static CommitHistory merge(const CommitHistory& branch1, const CommitHistory& branch2);


    ~CommitHistory();



};

void CommitHistory::commit(const std::string& message) {

    int hash = rand() % 10000; // Simulated hash

    Commit* newCommit = new Commit(hash, message);
    if (head == nullptr) // if head is nullptr then we make the head point to newNode
    {
        head = newCommit;
    }
    else
    {
        Commit* tempCommit = head;
        while (tempCommit -> next != nullptr) 
        {
            tempCommit = tempCommit -> next;
        }
        tempCommit->next = newCommit;// add new node to the end
    }


}

void CommitHistory::log() const {

    //display all commits with the arrow between them : commit1 <- commit2 <- ...
    Commit* tempCommit = head;
    int index = 1;
    while (tempCommit != nullptr)
    {
        std::cout << " commit" << index << " <- ";
        index++;
        tempCommit = tempCommit->next;
    }

    std::cout << " Nullptr";
}

void CommitHistory::gitShow(const int hash)
{
    Commit* current = head;
    while (current)
    {
        if (current->hash == hash)
        {
            std::cout << "Found Commit with the hash: " << hash << std::endl;
            return;
        }
        current = current->next;
    }

    std::cout << "\nDid not found Commit with the hash: " << hash << std::endl;
}

void CommitHistory::reset() {

    //release all memory.Display message : Last commit removed(reset).
    if (head == nullptr) 
    { 
        return;
    }

    if (head->next == nullptr)
    {
        delete head;
        head->next = nullptr;
        return;
    }

    Commit* current = head;
    Commit* previous = nullptr;

    while (current->next != nullptr)
    {
        previous = current;
        current = current->next;
    }

    previous->next = nullptr;
    delete current;

    std::cout << "\n Last commit removed(reset) \n";
}

CommitHistory CommitHistory::merge(const CommitHistory& branch1, const CommitHistory& branch2) {

    /*Create a new linked list that will have a first branch followed by branch 2.

        Create all new nodes so that original branch 1 and branch 2 are not touched.

        Display a message "Branches merged.” when done!

        Return new branch(linked list)
        */

    CommitHistory mergedBranch;
    Commit* list1 = branch1.head;
    while (list1 != nullptr)
    {
        mergedBranch.commit(list1->message);
        list1 = list1->next;
    }

    Commit* list2 = branch2.head;
    while (list2 != nullptr)
    {
        mergedBranch.commit(list2->message);
        list2 = list2->next;
    }

    std::cout << "\nBranches merged.\n";

    return mergedBranch;
}



CommitHistory::~CommitHistory() {

    //Release all memory
    while (head)
    {
        Commit* temp = head;
        head = head->next;
        delete temp;
    }

}



