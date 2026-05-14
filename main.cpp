// Name : Karim Doss
// ID : 900251296
// Cs2 Assignment BONUS

// CS2 BONUS ASSIGNMENT
// Social Network Analyzer

// This assignment we built a program that models a small social network with 30 users and their friendships.
// I built it using :
//- a hash table to store and search users by ID
//- linked lists to represent each user’s friends
//- an AVL tree to rank users by friend count
//- a queue to find the shortest connection between two users
// The program also includes friend recommendations based on mutual friends and saves or loads the users and friendships using text files


#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const int NUMBER_OF_USERS = 30;
const int TABLE_SIZE = 11;

// Represents one friend inside a user's linked list
struct FriendNode
{
    int friendID;
    FriendNode* next;
};

// Represents one user in the social network
struct User
{
    int id;
    string name;
    FriendNode* friends;
    int friendCount;
};

// Node used for chaining in the hash table
struct HashNode
{
    User* user;
    HashNode* next;
};

// Node used in the AVL tree ranking system
struct AVLNode
{
    User* user;
    AVLNode* left;
    AVLNode* right;
    int height;
};

// Simple array based queue used for BFS
struct Queue
{
    int data[NUMBER_OF_USERS];
    int front;
    int rear;
};

// Initializes one user with no friends
void initializeUser(User& u, int id, string name)
{
    u.id = id;
    u.name = name;
    u.friends = NULL;
    u.friendCount = 0;
}

// Hash function using the division method
int hashFunction(int id)
{
    return id % TABLE_SIZE;
}

//initializes Hash Table
void initializeTable(HashNode* table[])
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        table[i] = NULL;
    }
}

// Inserts a user into the hash table using chaining
void insertUser(HashNode* table[], User* user)
{
    int index = hashFunction(user->id);

    HashNode* p = new HashNode;
    p->user = user;
    p->next = table[index];

    table[index] = p;
}

// Searches for a user in the hash table by ID
User* lookupUser(HashNode* table[], int id)
{
    int index = hashFunction(id);

    HashNode* p = table[index];

    while (p != NULL)
    {
        if (p->user->id == id)
        {
            return p->user;
        }
        p = p->next;
    }

    return NULL;
}

// Removes a user from the hash table
void removeUser(HashNode* table[], int id)
{
    int index = hashFunction(id);

    HashNode* p = table[index];
    HashNode* previous = NULL;

    while (p != NULL)
    {
        if (p->user->id == id)
        {
            if (previous == NULL)
            {
                table[index] = p->next;
            } else {
                previous->next = p->next;
            }
            delete p;
            return;
        }
        previous = p;
        p = p->next;
    }
}

// Checks if a user already has another user as a friend
bool areFriends(User* user, int friendID)
{
    if (user == NULL)
    {
        return false;
    }

    FriendNode* p = user->friends;

    while (p != NULL)
    {
        if (p->friendID == friendID)
        {
            return true;
        }
        p = p->next;
    }

    return false;
}

// Adds a friendship in both users' linked lists
void addFriend(User* user1, User* user2)
{
    if (user1 == NULL || user2 == NULL)
    {
        return;
    }
    if (user1->id == user2->id)
    {
        return;
    }
    if (areFriends(user1, user2->id))
    {
        return;
    }
    FriendNode* p = new FriendNode;
    p->friendID = user2->id;
    p->next = user1->friends;
    user1->friends = p;
    user1->friendCount++;

    FriendNode* q = new FriendNode;
    q->friendID = user1->id;
    q->next = user2->friends;
    user2->friends = q;
    user2->friendCount++;
}

// Removes a friendship from both users' linked lists
void removeFriend(User* user1, User* user2)
{
    if (user1 == NULL || user2 == NULL)
    {
        return;
    }
    FriendNode* p = user1->friends;
    FriendNode* previous = NULL;

    while (p != NULL)
    {
        if (p->friendID == user2->id)
        {
            if (previous == NULL)
            {
                user1->friends = p->next;
            } else {
                previous->next = p->next;
            }
            delete p;
            user1->friendCount--;
            break;
        }
        previous = p;
        p = p->next;
    }

    p = user2->friends;
    previous = NULL;

    while (p != NULL)
    {
        if (p->friendID == user1->id)
        {
            if (previous == NULL)
            {
                user2->friends = p->next;
            } else {
                previous->next = p->next;
            }
            delete p;
            user2->friendCount--;
            break;
        }
        previous = p;
        p = p->next;
    }
}
// Prints the basic information of one user
void printUser(User u)
{
    cout << "ID: " << u.id << "  Name: " << u.name << "  Friends: " << u.friendCount << endl;
}

// Prints all friends of a specific user.
// The user's friend list only stores friend IDs, so the hash table is used to find each friend's full User information.
void printFriends(User* user, HashNode* table[])
{
    if (user == NULL)
    {
        return;
    }

    cout << user->name << "'s friends: ";

    FriendNode* p = user->friends;

    while (p != NULL)
    {
        User* friendUser = lookupUser(table, p->friendID);

        if (friendUser != NULL)
        {
            cout << friendUser->name << " ";
        }

        p = p->next;
    }

    cout << endl;
}

// Returns the larger of two integer values, used when updating the height of AVL tree nodes
int maxValue(int a, int b)
{
    if (a > b)
    {
        return a;
    }

    return b;
}

// Returns the height of an AVL node
int height(AVLNode* node)
{
    if (node == NULL)
    {
        return -1;
    }

    return node->height;
}

// Calculates the balance factor of an AVL node
int getBalance(AVLNode* node)
{
    if (node == NULL)
    {
        return 0;
    }
    return height(node->left) - height(node->right);
}

// Creates a new AVL tree node for a user. The node starts as a leaf with height 0
AVLNode* createAVLNode(User* user)
{
    AVLNode* node = new AVLNode;

    node->user = user;
    node->left = NULL;
    node->right = NULL;
    node->height = 0;

    return node;
}

// AVL comparison: users are ordered by friend count, then by ID
bool smaller(User* a, User* b)
{
    if (a->friendCount < b->friendCount)
    {
        return true;
    }

    if (a->friendCount == b->friendCount && a->id < b->id)
    {
        return true;
    }

    return false;
}

// Performs a right rotation to fix a Left-Left AVL imbalance
AVLNode* rightRotate(AVLNode* grandparent)
{
    AVLNode* temp = grandparent->left;

    grandparent->left = temp->right;
    temp->right = grandparent;

    grandparent->height = 1 + maxValue(height(grandparent->left), height(grandparent->right));
    temp->height = 1 + maxValue(height(temp->left), height(temp->right));

    return temp;
}

// Performs a left rotation to fix a Right-Right AVL imbalance
AVLNode* leftRotate(AVLNode* grandparent)
{
    AVLNode* temp = grandparent->right;

    grandparent->right = temp->left;
    temp->left = grandparent;

    grandparent->height = 1 + maxValue(height(grandparent->left), height(grandparent->right));
    temp->height = 1 + maxValue(height(temp->left), height(temp->right));

    return temp;
}

// Inserts a user into the AVL tree and balances it
AVLNode* insertAVL(AVLNode* node, User* user)
{
    if (node == NULL)
    {
        return createAVLNode(user);
    }

    if (smaller(user, node->user))
    {
        node->left = insertAVL(node->left, user);
    }
    else
    {
        node->right = insertAVL(node->right, user);
    }

    node->height = 1 + maxValue(height(node->left), height(node->right));

    int balance = getBalance(node);

    if (balance > 1 && smaller(user, node->left->user))
    {
        return rightRotate(node);
    }

    if (balance < -1 && !smaller(user, node->right->user))
    {
        return leftRotate(node);
    }

    if (balance > 1 && !smaller(user, node->left->user))
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && smaller(user, node->right->user))
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Prints the top K users with the highest friend counts. The AVL tree is visited from right to left because larger values are on the right.
void getTopKUsers(AVLNode* root, int k, int& count)
{
    if (root == NULL || count >= k)
    {
        return;
    }

    getTopKUsers(root->right, k, count);

    if (count < k)
    {
        cout << root->user->name << " - " << root->user->friendCount << " friends" << endl;
        count++;
    }

    getTopKUsers(root->left, k, count);
}

// Prints users whose friend count is between minimumFriends and maximumFriends
void getUsersInRange(AVLNode* root, int minimumFriends, int maximumFriends)
{
    if (root != NULL)
    {
        getUsersInRange(root->left, minimumFriends, maximumFriends);

        if (root->user->friendCount >= minimumFriends && root->user->friendCount <= maximumFriends)
        {
            cout << root->user->name << " - " << root->user->friendCount << " friends" << endl;
        }

        getUsersInRange(root->right, minimumFriends, maximumFriends);
    }
}

// Initializes an empty queue
void initializeQueue(Queue& q)
{
    q.front = 0;
    q.rear = -1;
}

// Checks whether the queue is empty
bool isEmpty(Queue q)
{
    return q.front > q.rear;
}

// Adds a value to the end of the queue
void enqueue(Queue& q, int value)
{
    q.rear++;
    q.data[q.rear] = value;
}

// Removes and returns the value at the front of the queue
int dequeue(Queue& q)
{
    int value = q.data[q.front];
    q.front++;
    return value;
}

// Finds the array index of a user using the user's ID
int getUserIndexByID(User users[], int id)
{
    for (int i = 0; i < NUMBER_OF_USERS; i++)
    {
        if (users[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

// Uses BFS to find the shortest connection distance between two users. The queue stores user IDs, and the distance array stores how far each user is from the start
void shortestConnection(User users[], HashNode* table[], int startID, int targetID)
{
    int visited[NUMBER_OF_USERS];
    int distance[NUMBER_OF_USERS];

    for (int i = 0; i < NUMBER_OF_USERS; i++)
    {
        visited[i] = 0;
        distance[i] = -1;
    }

    int startIndex = getUserIndexByID(users, startID);
    int targetIndex = getUserIndexByID(users, targetID);

    if (startIndex == -1 || targetIndex == -1)
    {
        cout << "User not found" << endl;
        return;
    }

    Queue q;
    initializeQueue(q);

    visited[startIndex] = 1;
    distance[startIndex] = 0;
    enqueue(q, startID);

    while (!isEmpty(q))
    {
        int currentID = dequeue(q);
        int currentIndex = getUserIndexByID(users, currentID);
        User* currentUser = lookupUser(table, currentID);

        if (currentUser != NULL)
        {
            FriendNode* p = currentUser->friends;
            while (p != NULL)
            {
                int friendIndex = getUserIndexByID(users, p->friendID);
                if (friendIndex != -1 && visited[friendIndex] == 0)
                {
                    visited[friendIndex] = 1;
                    distance[friendIndex] = distance[currentIndex] + 1;
                    enqueue(q, p->friendID);
                }
                p = p->next;
            }
        }
    }

    if (distance[targetIndex] == -1)
    {
        cout << "No connection found" << endl;
    } else {
        cout << "Shortest connection from " << lookupUser(table, startID)->name;
        cout << " to " << lookupUser(table, targetID)->name << " is ";
        cout << distance[targetIndex] << endl;
    }
}

// Counts how many mutual friends two users have. It traverses the first user's friend list and checks each ID in the second user's list
int countMutualFriends(User* user1, User* user2)
{
    int count = 0;
    if (user1 == NULL || user2 == NULL)
    {
        return 0;
    }

    FriendNode* p = user1->friends;
    while (p != NULL)
    {
        if (areFriends(user2, p->friendID))
        {
            count++;
        }
        p = p->next;
    }
    return count;
}

// Prints the recommendation AVL tree. The tree is visited from right to left to show higher-ranked users first
void printRecommendations(AVLNode* root, User* user, int& count)
{
    if (root != NULL)
    {
        printRecommendations(root->right, user, count);
        cout << root->user->name << " - ";
        cout << countMutualFriends(user, root->user) << " mutual friends - ";
        cout << root->user->friendCount << " total friends" << endl;

        count++;
        printRecommendations(root->left, user, count);
    }
}

// Recommends users who are not already friends and have at least one mutual friend. Recommended users are inserted into an AVL tree and printed by ranking.
void recommendFriends(User users[], User* user)
{
    AVLNode* root = NULL;

    for (int i = 0; i < NUMBER_OF_USERS; i++)
    {
        if (users[i].id != user->id && !areFriends(user, users[i].id))
        {
            if (countMutualFriends(user, &users[i]) > 0)
            {
                root = insertAVL(root, &users[i]);
            }
        }
    }
    cout << "Recommendations for " << user->name << ":" << endl;

    int count = 0;
    printRecommendations(root, user, count);

    if (count == 0)
    {
        cout << "No recommendations found" << endl;
    }
}

// Saves all users to users.txt. Only ID and name are saved here
void saveUsers(User users[])
{
    ofstream file;
    file.open("users.txt");

    for (int i = 0; i < NUMBER_OF_USERS; i++)
    {
        file << users[i].id << " " << users[i].name << endl;
    }
    file.close();
}

// Saves all friendships to friendships.txt. Each friendship is saved once by writing only when the first ID is smaller
void saveFriendships(User users[])
{
    ofstream file;
    file.open("friendships.txt");

    for (int i = 0; i < NUMBER_OF_USERS; i++)
    {
        FriendNode* p = users[i].friends;

        while (p != NULL)
        {
            if (users[i].id < p->friendID)
            {
                file << users[i].id << " " << p->friendID << endl;
            }
            p = p->next;
        }
    }
    file.close();
}

// Loads users from users.txt. Each loaded user is also inserted into the hash table
void loadUsers(User users[], HashNode* table[])
{
    ifstream file;
    file.open("users.txt");

    int id;
    string name;
    int i = 0;

    while (file >> id >> name && i < NUMBER_OF_USERS)
    {
        initializeUser(users[i], id, name);
        insertUser(table, &users[i]);
        i++;
    }
    file.close();
}

// Loads friendships from friendships.txt. Each pair of IDs is converted back into a friendship
void loadFriendships(HashNode* table[])
{
    ifstream file;
    file.open("friendships.txt");

    int id1;
    int id2;
    while (file >> id1 >> id2)
    {
        addFriend(lookupUser(table, id1), lookupUser(table, id2));
    }
    file.close();
}

//MAIN FUNCTION :)
int main()
{
    User users[NUMBER_OF_USERS];
    HashNode* table[TABLE_SIZE];

    initializeTable(table);

    string names[NUMBER_OF_USERS] =
    {
        "Omar", "Ali", "Mariam", "Youssef", "Nour",
        "Laila", "Karim", "Hana", "Fadi", "Mona",
        "Salma", "Ahmed", "Nada", "Tarek", "Farah",
        "Ziad", "Dina", "Hassan", "Yara", "Mostafa",
        "Jana", "Khaled", "Malak", "Seif", "Rana",
        "Adam", "Layla", "Amr", "Sarah", "Hussein"
    };

    // Creates 30 users and inserts them into the hash table
    for (int i = 0; i < NUMBER_OF_USERS; i++)
    {
        initializeUser(users[i], i + 1, names[i]);
        insertUser(table, &users[i]);
    }

    // Creates friendship relationships between users
    addFriend(lookupUser(table, 1), lookupUser(table, 2));
    addFriend(lookupUser(table, 1), lookupUser(table, 3));
    addFriend(lookupUser(table, 1), lookupUser(table, 4));
    addFriend(lookupUser(table, 1), lookupUser(table, 5));
    addFriend(lookupUser(table, 2), lookupUser(table, 5));
    addFriend(lookupUser(table, 2), lookupUser(table, 6));
    addFriend(lookupUser(table, 2), lookupUser(table, 7));
    addFriend(lookupUser(table, 3), lookupUser(table, 7));
    addFriend(lookupUser(table, 3), lookupUser(table, 8));
    addFriend(lookupUser(table, 4), lookupUser(table, 9));
    addFriend(lookupUser(table, 4), lookupUser(table, 10));
    addFriend(lookupUser(table, 5), lookupUser(table, 11));
    addFriend(lookupUser(table, 5), lookupUser(table, 12));
    addFriend(lookupUser(table, 6), lookupUser(table, 13));
    addFriend(lookupUser(table, 7), lookupUser(table, 14));
    addFriend(lookupUser(table, 8), lookupUser(table, 15));

    AVLNode* rankingRoot = NULL;
    // Builds the AVL ranking tree using all users
    for (int i = 0; i < NUMBER_OF_USERS; i++)
    {
        rankingRoot = insertAVL(rankingRoot, &users[i]);
    }
    cout << "All Users" << endl;
    for (int i = 0; i < NUMBER_OF_USERS; i++)
    {
        printUser(users[i]);
    }

    cout << endl;
    cout << "Lookup User 15" << endl;
    printUser(*lookupUser(table, 15));

    cout << endl;
    cout << "Friend Lists" << endl;
    printFriends(lookupUser(table, 1), table);
    printFriends(lookupUser(table, 2), table);
    printFriends(lookupUser(table, 3), table);

    cout << endl;
    cout << "Top 5 Users" << endl;
    int count = 0;
    getTopKUsers(rankingRoot, 5, count);

    cout << endl;
    cout << "Users With 2 To 4 Friends" << endl;
    getUsersInRange(rankingRoot, 2, 4);

    cout << endl;
    cout << "Shortest Connections" << endl;
    shortestConnection(users, table, 1, 14);
    shortestConnection(users, table, 1, 15);

    cout << endl;
    cout << "Friend Recommendations" << endl;
    recommendFriends(users, lookupUser(table, 1));

    cout << endl;
    cout << "Remove Friend" << endl;
    removeFriend(lookupUser(table, 1), lookupUser(table, 3));
    printFriends(lookupUser(table, 1), table);

    cout << endl;
    cout << "Remove User" << endl;
    removeUser(table, 30);

    if (lookupUser(table, 30) == NULL)
    {
        cout << "User removed" << endl;
    }

    cout << endl;
    cout << "File I/O" << endl;
    // Saves the current users and friendships to text files
    saveUsers(users);
    saveFriendships(users);

    User loadedUsers[NUMBER_OF_USERS];
    HashNode* loadedTable[TABLE_SIZE];

    initializeTable(loadedTable);
    // Loads users and friendships again to show that file I/O works
    loadUsers(loadedUsers, loadedTable);
    loadFriendships(loadedTable);

    printFriends(lookupUser(loadedTable, 1), loadedTable);

    return 0;
}