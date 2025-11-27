#include <iostream>
using namespace std;

int myStrLen(const char* s) {
    int c = 0;
    while (s[c] != '\0') c++;
    return c;
}

void myStrCpy(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

class LibraryItem {
private:
    char title[50];
    char author[50];
    char dueDate[20];

public:
    LibraryItem(const char* t="", const char* a="", const char* d="") {
        myStrCpy(title, t);
        myStrCpy(author, a);
        myStrCpy(dueDate, d);
    }

    virtual ~LibraryItem() {}

    const char* getTitle() { return title; }
    const char* getAuthor() { return author; }
    const char* getDueDate() { return dueDate; }

    void setTitle(const char* t) { myStrCpy(title, t); }
    void setAuthor(const char* a) { myStrCpy(author, a); }
    void setDueDate(const char* d) { myStrCpy(dueDate, d); }

    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() = 0;
};

class Book : public LibraryItem {
private:
    char isbn[20];

public:
    Book(const char* t, const char* a, const char* d, const char* i) : LibraryItem(t, a, d) {
        if (myStrLen(i) < 5) throw "Invalid ISBN";
        myStrCpy(isbn, i);
    }

    void checkOut() override {
        setDueDate("7 Days");
        cout << "Book Checked Out\n";
    }

    void returnItem() override {
        setDueDate("None");
        cout << "Book Returned\n";
    }

    void displayDetails() override {
        cout << "Book: " << getTitle() << ", " << getAuthor() << ", " << getDueDate() << endl;
    }
};

class DVD : public LibraryItem {
private:
    int duration;

public:
    DVD(const char* t, const char* a, const char* d, int dur) : LibraryItem(t, a, d) {
        if (dur <= 0) throw "Invalid Duration";
        duration = dur;
    }

    void checkOut() override {
        setDueDate("3 Days");
        cout << "DVD Checked Out\n";
    }

    void returnItem() override {
        setDueDate("None");
        cout << "DVD Returned\n";
    }

    void displayDetails() override {
        cout << "DVD: " << getTitle() << ", " << getAuthor() << ", " << getDueDate() << endl;
    }
};

class Magazine : public LibraryItem {
private:
    int issue;

public:
    Magazine(const char* t, const char* a, const char* d, int i) : LibraryItem(t, a, d) {
        if (i <= 0) throw "Invalid Issue Number";
        issue = i;
    }

    void checkOut() override {
        setDueDate("5 Days");
        cout << "Magazine Checked Out\n";
    }

    void returnItem() override {
        setDueDate("None");
        cout << "Magazine Returned\n";
    }

    void displayDetails() override {
        cout << "Magazine: " << getTitle() << ", " << getAuthor() << ", " << getDueDate() << endl;
    }
};

int main() {
    const int MAX = 10;
    LibraryItem* items[MAX];
    int count = 0;
    int choice;

    while (true) {
        cout << "\n1 Add Book\n2 Add DVD\n3 Add Magazine\n4 Show All\n5 Check Out\n6 Return Item\n7 Exit\nEnter: ";
        cin >> choice;

        if (choice == 7) break;

        try {
            if (choice == 1) {
                char t[50], a[50], i[20];
                cout << "Title: "; cin >> t;
                cout << "Author: "; cin >> a;
                cout << "ISBN: "; cin >> i;
                items[count++] = new Book(t, a, "None", i);
            }

            else if (choice == 2) {
                char t[50], a[50];
                int dur;
                cout << "Title: "; cin >> t;
                cout << "Author: "; cin >> a;
                cout << "Duration: "; cin >> dur;
                items[count++] = new DVD(t, a, "None", dur);
            }

            else if (choice == 3) {
                char t[50], a[50];
                int is;
                cout << "Title: "; cin >> t;
                cout << "Author: "; cin >> a;
                cout << "Issue: "; cin >> is;
                items[count++] = new Magazine(t, a, "None", is);
            }

            else if (choice == 4) {
                for (int i=0;i<count;i++) items[i]->displayDetails();
            }

            else if (choice == 5) {
                int idx;
                cout << "Item Index: "; cin >> idx;
                items[idx]->checkOut();
            }

            else if (choice == 6) {
                int idx;
                cout << "Item Index: "; cin >> idx;
                items[idx]->returnItem();
            }

        } catch (const char* msg) {
            cout << "Error: " << msg << endl;
        } catch (...) {
            cout << "Unknown Error\n";
        }
    }

    for (int i=0;i<count;i++) delete items[i];
    return 0;
}
