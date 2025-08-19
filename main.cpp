/*
  LRU cache is implemented using doubly linked list and hashing
  In DLL we will have head pointer which will point to least recently accesed element and tail will point to recently accesed element
  during put operation whether the element is present or not present it will become the  recently accesed  node so we will put it into tail
  If capacity is full and insertation needs to be performed we will remove the node at head because it is least recently used
*/

#include<iostream>
#include<unordered_map>

class LRUCache {

private:
   struct Node
    {
            int m_key;
            int m_value;
            Node* m_next;
            Node* m_prev;
    };
    int t_cap{};
    int c_cap{};
    Node* m_head{nullptr};
    Node* m_tail{nullptr}; 
    std::unordered_map<int,Node*> cache;
public:
    LRUCache(int capacity)
    :t_cap{capacity}
    {

    }
    
   
    void removekey(Node* temp)
    {
        if(m_head==temp)
        {
            m_head=m_head->m_next;
            if(m_head){m_head->m_prev=nullptr;}
        }
        else if(temp->m_next==nullptr)
        {
            m_tail=temp->m_prev;
            m_tail->m_next=nullptr;

        }
        else
        {
            temp->m_prev->m_next=temp->m_next;
            temp->m_next->m_prev=temp->m_prev;
        }

    }
    void insertkey(Node* temp)
    {
        if(m_head==nullptr)
        {

            m_head=temp;
            m_tail=temp;
        }
        else
        {
            m_tail->m_next=temp;
            temp->m_prev=m_tail;
            m_tail=temp;
            temp->m_next=nullptr;
        }
    }
    Node* createNode(int key,int value)
    {
        Node* temp=new Node;
        temp->m_key=key;
        temp->m_value=value;
        temp->m_prev=nullptr;
        temp->m_next=nullptr;
        return temp;
    }

    int get(int key) {
        if(cache.find(key)!=cache.end() && cache[key]!=nullptr)
        {
            removekey(cache[key]);
            insertkey(cache[key]);
            return cache[key]->m_value;

        }
        return -1;
        
    }

    void put(int key, int value) {
        if(cache.find(key)!=cache.end() && cache[key]!=nullptr)
        {
            cache[key]->m_value=value;
            removekey(cache[key]);
            insertkey(cache[key]);
        }
        else if(c_cap<t_cap)
        {
            ++c_cap;
            cache[key]=createNode(key,value);
            insertkey(cache[key]);
        }
        else
        {
            Node* temp=m_head;
            cache[m_head->m_key]=nullptr;
            removekey(m_head);
            delete temp;
            cache[key]=createNode(key,value);
            insertkey(cache[key]);
        }
    }

    ~LRUCache()
    {
        Node* temp{};
        while(m_head!=nullptr)
        {
            temp=m_head;
            m_head=m_head->m_next;
            delete temp;
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */

 int main()
 {
    LRUCache cache{4};
    cache.put(1,5);
    cache.put(2,3);
    cache.put(5,4);
    std::cout<<cache.get(1)<<'\n';
    std::cout<<cache.get(6)<<'\n';
    cache.put(1,6);
    cache.put(6,3);
    cache.put(7,4);
    std::cout<<cache.get(2)<<'\n';
    return 0;
 }