#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

class BookWaitlist
{
    class Waitlist
    {
        class Node
        {
        public:
            string id;
            Node *prev, *next;

            Node(string id) : id(id), prev(nullptr), next(nullptr) {}
            Node(string id, Node *prev, Node *next) : id(id), prev(prev), next(next) {}
        };

    public:
        Node *head, *tail;
        unordered_map<string, Node *> curr_students;

        Waitlist()
        {
            head = new Node("\0");
            tail = new Node("\0");
            head->next = tail;
            tail->prev = head;
        }

        ~Waitlist()
        {
            Node *curr = head;
            while (curr != nullptr)
            {
                Node *next_node = curr->next;
                delete curr;
                curr = next_node;
            }
            head = nullptr;
            tail = nullptr;
        }

        void reserve(string id)
        {
            if (curr_students.find(id) != curr_students.end())
                return;

            Node *curr_node = new Node(id);
            Node *prev_node = tail->prev;

            prev_node->next = curr_node;
            curr_node->prev = prev_node;
            curr_node->next = tail;
            tail->prev = curr_node;

            curr_students[id] = curr_node;
        }

        void unreserve(string id)
        {
            auto it = curr_students.find(id);
            if (it == curr_students.end())
                return;

            Node *curr_node = it->second;
            Node *prev_node = curr_node->prev, *next_node = curr_node->next;

            prev_node->next = next_node;
            next_node->prev = prev_node;

            curr_node->prev = curr_node->next = nullptr;
            curr_students.erase(it);
            delete (curr_node);
            curr_node = nullptr;
        }

        string process_next_request()
        {
            if (curr_students.empty())
                return "EMPTY";

            Node *curr_node = head->next;
            string id = curr_node->id;
            Node *prev_node = curr_node->prev, *next_node = curr_node->next;

            prev_node->next = next_node;
            next_node->prev = prev_node;

            curr_students.erase(id);
            delete (curr_node);
            curr_node = nullptr;
            return id;
        }
    };

public:
    unordered_map<string, Waitlist> bookWaitlist;

    void joinWaitlist(string isbn, string student_id)
    {
        bookWaitlist[isbn].reserve(student_id);
    }

    void cancelReservation(string isbn, string student_id)
    {
        if (bookWaitlist.find(isbn) == bookWaitlist.end())
            return;
        bookWaitlist[isbn].unreserve(student_id);
    }

    string issueNextBook(string isbn)
    {
        auto it = bookWaitlist.find(isbn);
        if (it == bookWaitlist.end())
            return "EMPTY";
        return it->second.process_next_request();
    }
};

int main()
{
    BookWaitlist bwm;
    bwm.joinWaitlist("ISBN-101", "S1");
    bwm.joinWaitlist("ISBN-101", "S2");
    bwm.joinWaitlist("ISBN-101", "S3");
    bwm.cancelReservation("ISBN-101", "S2");
    cout << bwm.issueNextBook("ISBN-101") << "\n";
    cout << bwm.issueNextBook("ISBN-101") << "\n";

    BookWaitlist bwm2;
    bwm2.joinWaitlist("ISBN-202", "S10");
    bwm2.joinWaitlist("ISBN-303", "S20");
    bwm2.cancelReservation("ISBN-202", "S10");
    cout << bwm2.issueNextBook("ISBN-202") << "\n";
    cout << bwm2.issueNextBook("ISBN-303") << "\n";
    return 0;
}