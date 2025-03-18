#include "two_way_list.hh"
#include <iostream>
#include <memory>

using namespace std;

TwoWayList::TwoWayList():
    first_(nullptr),
    last_(),
    count_(0) {
}

int TwoWayList::length() const {
    return count_;
}

bool TwoWayList::has_value(int value) const {
    shared_ptr<List_item> current_ptr = first_;

    while ( current_ptr != nullptr ) {
        if ( current_ptr->data == value ) {
            return true;
        } else if ( current_ptr->data > value ) {
            return false;
        }

        current_ptr = current_ptr->next;
    }

    return false;
}

void TwoWayList::print() const {
    shared_ptr<List_item> printable_ptr = first_;

    cout << "Number of elements in the list: " << length() << endl;

    while ( printable_ptr != nullptr ) {
        cout << printable_ptr->data << " ";
        printable_ptr = printable_ptr->next;
    }

    cout << endl;
}

void TwoWayList::print_reverse() const {
    shared_ptr<List_item> printable_ptr = last_.lock();

    cout << "Number of elements in the list: " << length() << endl;

    while ( printable_ptr != nullptr ) {
        cout << printable_ptr->data << " ";
        printable_ptr = printable_ptr->prev.lock();
    }

    cout << endl;
}

bool TwoWayList::remove_value(int removable_item) {
    if (length() == 0) {
        return false;
    }

    shared_ptr<List_item> removable_ptr = first_;

    while (removable_ptr != nullptr) {
        if (removable_ptr->data == removable_item) {
            break;
        }
        removable_ptr = removable_ptr->next;
    }

    if (!removable_ptr) {
        return false;  // Arvoa ei löytynyt
    }

    // Ainoa alkio listassa
    if (first_ == removable_ptr && last_.lock() == removable_ptr) {
        first_ = nullptr;
        last_.reset();
    }
    // Poistetaan ensimmäinen alkio
    else if (first_ == removable_ptr) {
        first_ = first_->next;
        first_->prev.reset();
    }
    // Poistetaan viimeinen alkio
    else if (last_.lock() == removable_ptr) {
        last_ = removable_ptr->prev;
        last_.lock()->next = nullptr;
    }
    // Poistetaan keskeltä
    else {
        removable_ptr->prev.lock()->next = removable_ptr->next;
        removable_ptr->next->prev = removable_ptr->prev;
    }

    --count_;
    return true;
}

bool TwoWayList::insert_in_numerical_order(int insertable_item) {
    shared_ptr<List_item> insertable_ptr = make_shared<List_item>();
    insertable_ptr->data = insertable_item;

    // Tyhjä lista
    if (length() == 0) {
        insertable_ptr->next = nullptr;
        insertable_ptr->prev.reset();
        first_ = insertable_ptr;
        last_ = insertable_ptr;
    }
    // Lisätään listan alkuun
    else if (insertable_item <= first_->data) {
        insertable_ptr->next = first_;
        insertable_ptr->prev.reset();
        first_->prev = insertable_ptr;
        first_ = insertable_ptr;
    }
    // Lisätään listan loppuun
    else if (insertable_item >= last_.lock()->data) {
        insertable_ptr->next = nullptr;
        insertable_ptr->prev = last_;
        last_.lock()->next = insertable_ptr;
        last_ = insertable_ptr;
    }
    // Lisätään keskelle
    else {
        shared_ptr<List_item> current_ptr = first_;

        while (current_ptr->data < insertable_item) {
            current_ptr = current_ptr->next;
        }

        insertable_ptr->next = current_ptr;
        insertable_ptr->prev = current_ptr->prev;

        current_ptr->prev.lock()->next = insertable_ptr;
        current_ptr->prev = insertable_ptr;
    }

    ++count_;
    return true;
}

void TwoWayList::remove_duplicates() {
    if (length() < 2) return;

    shared_ptr<List_item> current = first_;

    while (current != nullptr && current->next != nullptr) {
        if (current->data == current->next->data) {
            // Tallenna poistettava solmu
            shared_ptr<List_item> duplicate = current->next;

            // Yhdistä nykyinen solmu ohittamalla duplikaatti
            current->next = duplicate->next;

            // Päivitä seuraavan solmun prev-osoitin, jos se ei ole nullptr
            if (duplicate->next) {
                duplicate->next->prev = current;
            }
            // Jos poistettiin viimeinen alkio, päivitä last_
            else {
                last_ = current;
            }

            --count_;
        }
        else {
            // Siirrytään eteenpäin vain, jos ei poistettu solmua
            current = current->next;
        }
    }
}


