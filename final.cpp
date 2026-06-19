#include <iostream>
using namespace std;
template<class T>
class node
{
    public :
    node *next;
    T value;

};
template <class T>
class linkedlist
{
    public :
int size = 0;
node<T> *head = NULL;
void insert(T data)
        {
            node<T> *last;
            node<T> *newnode;
            newnode = new node<T>;
            newnode->value = data;

            if (head == NULL)
            {
                head = newnode;
                newnode->next = NULL;
                size++;
            }
            else
            {
                last = head;
                while (last->next != NULL)
                {
                    last = last->next;
                }
                last->next = newnode;
                newnode->next = NULL;
                size++;
            }
}
void display()
{
    node<T> *current;
    
    if(head == NULL)
    {
        cout << " The list is empty ";
    }
    else 
    {
        current = head;
        while (current != NULL)
        {
            cout << current->value << "\n";
            current = current->next;
        }
        
    }
}
void insert2(T num)
{
    int pos, non = 0;
    cin >> pos;
    node<T> *pointer = head;
    node<T> *new_node = new node<T>;
    new_node->value = num;
  while (non != pos-1)
  {
      pointer = pointer->next;
      non++;
  }
  new_node->next = pointer->next;
  pointer->next = new_node;
  size++;
}
void DeleteEnd()
{
    if (head == NULL)
    {
        cout << " The list is empty ";
    }
    else 
    {
        node<T> *last = head;
        while (last->next->next != NULL)
        {
            last = last->next;
        }
        delete last->next;
        last->next = NULL;
        }
        size--;
}
void DeleteFirst()
{
    if (head == NULL)
    {
        cout << " The list is empty ";
    }
    else 
    {
        node<T> *last;
        last = head;
        head = last->next;
        delete last;
        size--;
    }
}
void DeleteAt()
{
    node<T> *last = head;
    node<T> *now = head;
    int pos, non = 0;
    cin >> pos;
    if (head == NULL)
    {
        cout << " The list is empty ";
    }
    else 
    {
        while (non != pos-1)
        {
            now = last;
            last = last->next;
            non++;
        }

        now->next = last->next;
        delete last;
        size--;
        }
    }
};
int main()
{
    linkedlist<int> list;
    
    list.insert(5);
    list.insert(10);
    list.insert2(30);
    list.insert(15);
    list.insert(20);
    list.insert(25);
    list.insert(35);
    list.DeleteEnd();
    list.DeleteAt();
    list.DeleteFirst();
    list.display();
    cout << "\nThe number of elements : " << list.size;
}