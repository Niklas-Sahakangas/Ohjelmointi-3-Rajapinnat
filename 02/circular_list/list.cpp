#include "list.hh"
#include <iostream>

using namespace std;

List::List(): first_(nullptr), last_(nullptr)
{

}

List::~List()
{

}

void List::insert_at_the_beginning(int i)
{
    auto new_item = make_shared<List_item>();
    new_item->data = i;
    new_item->next = first_;

    if (!first_)
    {
        last_ = new_item;
    }
    first_ = new_item;
}

void List::insert_at_the_end(int i)
{
    auto new_item = make_shared<List_item>();
    new_item->data = i;
    new_item->next = nullptr;

    if (!last_)
    {
        first_ = last_ = new_item;
    }
    else{
        last_->next = new_item;
        last_=new_item;
    }

}

void List::remove_first()
{
    if (first_)
    {
        first_ = first_->next;
        if (!first_)
        {
            last_ = nullptr;
        }
    }
}

void List::remove_last()
{
    if(! first_){
        return;
    }
    if(first_==last_){
       first_ = last_=nullptr;
       return;
    }

    auto current = first_;

    while (current->next != last_) {
        current = current->next;
    }

    current->next=nullptr;
    last_ = current;
}

void List::print()
{
    auto current = first_;
    if (first_ == nullptr and last_ == nullptr){
        cout << "No elements" << endl;
        return;
    }else{
        cout << "List elements:";
        while(current){
            cout << " " << current->data;
            current = current->next;
        }
        cout << endl;
    }
}
