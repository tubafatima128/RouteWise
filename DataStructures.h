#pragma once
#include <iostream>
#include <string>
#include <limits>
using namespace std;

inline bool readInt(const string& prompt, int& value) {
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid numeric input. Operation cancelled.\n";
        return false;
    }
    return true;
}

inline bool readDouble(const string& prompt, double& value) {
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid numeric input. Operation cancelled.\n";
        return false;
    }
    return true;
}

struct Customer {
    int id;
    string name, phone, address;
    Customer* next;
};

struct Parcel {
    int id, customerId, priority, arrival;
    string source, destination, status;
    double weight;
    Parcel* next;
};

struct HistoryNode {
    int parcelId;
    string oldStatus, newStatus;
    HistoryNode* next;
};

struct UndoNode {
    Parcel* parcel;
    string oldStatus, newStatus;
    UndoNode* next;
};

struct QueueNode {
    Parcel* parcel;
    QueueNode* next;
};

struct TreeNode {
    int key;
    TreeNode* left;
    TreeNode* right;
    int height;
};

struct Edge {
    int to, weight;
    Edge* next;
};

class DeliveryQueue {
    QueueNode* frontNode;
    QueueNode* rearNode;
public:
    DeliveryQueue() {
        frontNode = rearNode = NULL;
    }
    ~DeliveryQueue() {
        while (!empty()) remove();
    }
    bool empty() {
        return frontNode == NULL;
    }
    void add(Parcel* p) {
        QueueNode* n = new QueueNode;
        n->parcel = p;
        n->next = NULL;
        if (rearNode == NULL) frontNode = rearNode = n;
        else {
            rearNode->next = n;
            rearNode = n;
        }
    }
    Parcel* remove() {
        if (empty()) return NULL;
        QueueNode* temp = frontNode;
        Parcel* p = temp->parcel;
        frontNode = frontNode->next;
        if (frontNode == NULL) rearNode = NULL;
        delete temp;
        return p;
    }
    void addFront(Parcel* p) {
        QueueNode* n = new QueueNode;
        n->parcel = p;
        n->next = frontNode;
        frontNode = n;
        if (rearNode == NULL) rearNode = n;
    }
    bool removeParcel(Parcel* target) {
        QueueNode* cur = frontNode;
        QueueNode* prev = NULL;
        while (cur != NULL) {
            if (cur->parcel == target) {
                if (prev == NULL) frontNode = cur->next;
                else prev->next = cur->next;
                if (rearNode == cur) rearNode = prev;
                delete cur;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
    void display() {
        QueueNode* p = frontNode;
        while (p != NULL) {
            cout << p->parcel->id << " ";
            p = p->next;
        }
        if (frontNode == NULL) cout << "Empty";
        cout << endl;
    }
};

class UrgentHeap {
    Parcel** data;
    int count, capacity;

    bool higher(Parcel* a, Parcel* b) {
        if (a->priority != b->priority) return a->priority > b->priority;
        return a->arrival < b->arrival;
    }
    void swapItems(int a, int b) {
        Parcel* t = data[a];
        data[a] = data[b];
        data[b] = t;
    }
    void up(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (higher(data[i], data[p])) {
                swapItems(i, p);
                i = p;
            } else break;
        }
    }
    void down(int i) {
        while (true) {
            int left = 2 * i + 1, right = 2 * i + 2, best = i;
            if (left < count && higher(data[left], data[best])) best = left;
            if (right < count && higher(data[right], data[best])) best = right;
            if (best == i) break;
            swapItems(i, best);
            i = best;
        }
    }
    void grow() {
        int newCapacity = capacity * 2;
        Parcel** temp = new Parcel*[newCapacity];
        for (int i = 0; i < count; i++) temp[i] = data[i];
        delete[] data;
        data = temp;
        capacity = newCapacity;
    }
public:
    UrgentHeap() {
        capacity = 10;
        count = 0;
        data = new Parcel*[capacity];
    }
    ~UrgentHeap() {
        delete[] data;
    }
    bool empty() {
        return count == 0;
    }
    void add(Parcel* p) {
        if (count == capacity) grow();
        data[count] = p;
        up(count);
        count++;
    }
    Parcel* remove() {
        if (empty()) return NULL;
        Parcel* p = data[0];
        count--;
        if (count > 0) {
            data[0] = data[count];
            down(0);
        }
        return p;
    }
    bool removeParcel(Parcel* target) {
        int index = -1;
        for (int i = 0; i < count; i++) {
            if (data[i] == target) { index = i; break; }
        }
        if (index == -1) return false;
        count--;
        if (index < count) {
            data[index] = data[count];
            if (index > 0 && higher(data[index], data[(index - 1) / 2])) up(index);
            else down(index);
        }
        return true;
    }
    void display() {
        if (count == 0) cout << "Empty";
        for (int i = 0; i < count; i++)
            cout << data[i]->id << "(priority " << data[i]->priority << ") ";
        cout << endl;
    }
};

class HashTable {
    struct Entry {
        Parcel* parcel;
        int state;
    };
    Entry* table;
    int capacity, count;

    int hash(int id) {
        return id % capacity;
    }
    void insertDirect(Parcel* p) {
        int index = hash(p->id);
        while (table[index].state == 1)
            index = (index + 1) % capacity;
        table[index].parcel = p;
        table[index].state = 1;
        count++;
    }
    void resizeTable() {
        Entry* old = table;
        int oldCapacity = capacity;
        capacity *= 2;
        table = new Entry[capacity];
        for (int i = 0; i < capacity; i++) {
            table[i].parcel = NULL;
            table[i].state = 0;
        }
        count = 0;
        for (int i = 0; i < oldCapacity; i++)
            if (old[i].state == 1) insertDirect(old[i].parcel);
        delete[] old;
    }
public:
    HashTable() {
        capacity = 11;
        count = 0;
        table = new Entry[capacity];
        for (int i = 0; i < capacity; i++) {
            table[i].parcel = NULL;
            table[i].state = 0;
        }
    }
    ~HashTable() {
        delete[] table;
    }
    void add(Parcel* p) {
        if ((count + 1) * 10 >= capacity * 7) resizeTable();
        insertDirect(p);
    }
    Parcel* search(int id) {
        int index = hash(id), start = index;
        while (table[index].state != 0) {
            if (table[index].state == 1 && table[index].parcel->id == id)
                return table[index].parcel;
            index = (index + 1) % capacity;
            if (index == start) break;
        }
        return NULL;
    }
};

inline int height(TreeNode* n) {
    return n == NULL ? 0 : n->height;
}

inline int maxValue(int a, int b) {
    return a > b ? a : b;
}

inline TreeNode* newTreeNode(int key) {
    TreeNode* n = new TreeNode;
    n->key = key;
    n->left = n->right = NULL;
    n->height = 1;
    return n;
}

inline TreeNode* bstInsert(TreeNode* root, int key) {
    if (root == NULL) return newTreeNode(key);
    if (key < root->key) root->left = bstInsert(root->left, key);
    else if (key > root->key) root->right = bstInsert(root->right, key);
    root->height = 1 + maxValue(height(root->left), height(root->right));
    return root;
}

inline TreeNode* treeSearch(TreeNode* root, int key) {
    if (root == NULL || root->key == key) return root;
    if (key < root->key) return treeSearch(root->left, key);
    return treeSearch(root->right, key);
}

inline void inorder(TreeNode* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

inline void deleteTree(TreeNode* root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

inline TreeNode* rotateRight(TreeNode* y) {
    TreeNode* x = y->left;
    TreeNode* t = x->right;
    x->right = y;
    y->left = t;
    y->height = 1 + maxValue(height(y->left), height(y->right));
    x->height = 1 + maxValue(height(x->left), height(x->right));
    return x;
}

inline TreeNode* rotateLeft(TreeNode* x) {
    TreeNode* y = x->right;
    TreeNode* t = y->left;
    y->left = x;
    x->right = t;
    x->height = 1 + maxValue(height(x->left), height(x->right));
    y->height = 1 + maxValue(height(y->left), height(y->right));
    return y;
}

inline int balance(TreeNode* n) {
    return n == NULL ? 0 : height(n->left) - height(n->right);
}

inline TreeNode* avlInsert(TreeNode* root, int key) {
    if (root == NULL) return newTreeNode(key);
    if (key < root->key) root->left = avlInsert(root->left, key);
    else if (key > root->key) root->right = avlInsert(root->right, key);
    else return root;

    root->height = 1 + maxValue(height(root->left), height(root->right));
    int b = balance(root);

    if (b > 1 && key < root->left->key) return rotateRight(root);
    if (b < -1 && key > root->right->key) return rotateLeft(root);
    if (b > 1 && key > root->left->key) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    if (b < -1 && key < root->right->key) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
}
