#include <iostream>
#include <cstdlib>

using namespace std;
const int MAX = 50;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(10000, '\n');
    cin.get();
}

class Node {
public:
    int data;
    Node* next;
    Node(int d) {
        data = d;
        next = NULL;
    }
};

class User {
public:
    int id;
    char name[30];
    Node* head;
    int degree;
    User() {
        id = 0;
        name[0] = '\0';
        head = NULL;
        degree = 0;
    }
};

int sameString(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == b[i];
}

void copyString(char to[], char from[]) {
    int i = 0;
    while (from[i] != '\0' && i < 29) {
        to[i] = from[i];
        i++;
    }
    to[i] = '\0';
}

struct SortableUser {
    int id;
    char name[30];
    int degree;
};

struct Topic {
    char tag[30];
    int frequency;
};

class PostNode {
public:
    int postId;
    char content[200];
    PostNode* next;
    PostNode(int id, char text[]) {
        postId = id;
        int i = 0;
        while (text[i] != '\0' && i < 199) {
            content[i] = text[i];
            i++;
        }
        content[i] = '\0';
        next = NULL;
    }
};

class TopicNode {
public:
    char tag[30];
    int frequency;
    TopicNode* next;
    TopicNode(char word[]) {
        copyString(tag, word);
        frequency = 1;
        next = NULL;
    }
};

class HashTable {
private:
    static const int SIZE = 101;
    TopicNode* table[SIZE];
    int hashFunction(char word[]) {
        int value = 0;
        for (int i = 0; word[i] != '\0'; i++)
            value = (value * 31 + word[i]) % SIZE;
        return value;
    }
public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) table[i] = NULL;
    }
    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            TopicNode* temp = table[i];
            while (temp != NULL) {
                TopicNode* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }
    void insertTopic(char word[]) {
        if (word[0] == '\0') return;
        int index = hashFunction(word);
        TopicNode* temp = table[index];
        while (temp != NULL) {
            if (sameString(temp->tag, word)) {
                temp->frequency++;
                return;
            }
            temp = temp->next;
        }
        TopicNode* n = new TopicNode(word);
        n->next = table[index];
        table[index] = n;
    }
    int searchTopic(char word[]) {
        int index = hashFunction(word);
        TopicNode* temp = table[index];
        while (temp != NULL) {
            if (sameString(temp->tag, word)) return temp->frequency;
            temp = temp->next;
        }
        return 0;
    }
    void removeTopic(char word[]) {
        int index = hashFunction(word);
        TopicNode* temp = table[index];
        TopicNode* prev = NULL;
        while (temp != NULL && !sameString(temp->tag, word)) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == NULL) return;
        temp->frequency--;
        if (temp->frequency == 0) {
            if (prev == NULL) table[index] = temp->next;
            else prev->next = temp->next;
            delete temp;
        }
    }
    int getAllTopics(Topic topics[]) {
        int count = 0;
        for (int i = 0; i < SIZE; i++) {
            TopicNode* temp = table[i];
            while (temp != NULL && count < 500) {
                copyString(topics[count].tag, temp->tag);
                topics[count].frequency = temp->frequency;
                count++;
                temp = temp->next;
            }
        }
        return count;
    }
    void showTopicFrequency(char word[]) {
        int frequency = searchTopic(word);
        if (frequency == 0) cout << "Topic not found\n";
        else cout << word << " has appeared " << frequency << " time(s).\n";
    }
};

class PostManager {
private:
    struct UserPosts {
        int userId;
        PostNode* head;
    } users[MAX];
    int userCount;
    int nextPostId;
    HashTable topics;
    int findUser(int id) {
        for (int i = 0; i < userCount; i++)
            if (users[i].userId == id) return i;
        return -1;
    }
    void extractHashtags(char text[], int add) {
        int i = 0;
        while (text[i] != '\0') {
            if (text[i] == '#') {
                char word[30];
                int j = 0;
                i++;
                while (text[i] != '\0' && j < 29 &&
                       ((text[i] >= 'a' && text[i] <= 'z') ||
                        (text[i] >= 'A' && text[i] <= 'Z') ||
                        (text[i] >= '0' && text[i] <= '9') || text[i] == '_')) {
                    char c = text[i];
                    if (c >= 'A' && c <= 'Z') c = c + 32;
                    word[j++] = c;
                    i++;
                }
                word[j] = '\0';
                if (j > 0) {
                    if (add == 1) topics.insertTopic(word);
                    else topics.removeTopic(word);
                }
            } else i++;
        }
    }
public:
    PostManager() {
        userCount = 0;
        nextPostId = 1;
    }
    ~PostManager() {
        for (int i = 0; i < userCount; i++) {
            PostNode* temp = users[i].head;
            while (temp != NULL) {
                PostNode* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }
    void addPost(int userId, char text[]) {
        int index = findUser(userId);
        if (index == -1) {
            if (userCount == MAX) {
                cout << "Post storage is full.\n";
                return;
            }
            index = userCount++;
            users[index].userId = userId;
            users[index].head = NULL;
        }
        PostNode* n = new PostNode(nextPostId++, text);
        if (users[index].head == NULL) users[index].head = n;
        else {
            PostNode* temp = users[index].head;
            while (temp->next != NULL) temp = temp->next;
            temp->next = n;
        }
        extractHashtags(text, 1);
        cout << "Post added successfully. Post ID: " << n->postId << "\n";
    }
    void showPosts(int userId) {
        int index = findUser(userId);
        if (index == -1 || users[index].head == NULL) {
            cout << "No posts found for this user.\n";
            return;
        }
        cout << "\nPosts of user ID " << userId << ":\n";
        PostNode* temp = users[index].head;
        while (temp != NULL) {
            cout << "Post ID " << temp->postId << ": " << temp->content << "\n";
            temp = temp->next;
        }
    }
    void deletePost(int userId, int postId) {
        int index = findUser(userId);
        if (index == -1) {
            cout << "No posts found for this user.\n";
            return;
        }
        PostNode* temp = users[index].head;
        PostNode* prev = NULL;
        while (temp != NULL && temp->postId != postId) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == NULL) {
            cout << "Post ID not found.\n";
            return;
        }
        if (prev == NULL) users[index].head = temp->next;
        else prev->next = temp->next;
        extractHashtags(temp->content, 0);
        delete temp;
        cout << "Post deleted and hashtag frequencies updated.\n";
    }
    void searchTopic(char word[]) {
        if (word[0] == '#') {
            for (int i = 0; word[i] != '\0'; i++) word[i] = word[i + 1];
        }
        for (int i = 0; word[i] != '\0'; i++)
            if (word[i] >= 'A' && word[i] <= 'Z') word[i] = word[i] + 32;
        topics.showTopicFrequency(word);
    }
    int getTrendingTopics(Topic allTopics[]) {
        return topics.getAllTopics(allTopics);
    }
};

class Graph {
private:
    User users[MAX];
    int count;
    void insertEdge(int index, int friendId) {
        Node* n = new Node(friendId);
        if (users[index].head == NULL || users[index].head->data > friendId) {
            n->next = users[index].head;
            users[index].head = n;
        } else {
            Node* temp = users[index].head;
            while (temp->next != NULL && temp->next->data < friendId) {
                temp = temp->next;
            }
            n->next = temp->next;
            temp->next = n;
        }
        users[index].degree++;
    }
    void deleteEdge(int index, int friendId) {
        Node* temp = users[index].head;
        Node* prev = NULL;
        while (temp != NULL && temp->data != friendId) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == NULL) return;
        if (prev == NULL) users[index].head = temp->next;
        else prev->next = temp->next;
        delete temp;
        users[index].degree--;
    }
    int isConnected(int index, int friendId) {
        Node* temp = users[index].head;
        while (temp != NULL) {
            if (temp->data == friendId) return 1;
            temp = temp->next;
        }
        return 0;
    }
    void mergeUsers(SortableUser arr[], int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;
        SortableUser* L = new SortableUser[n1];
        SortableUser* R = new SortableUser[n2];
        for (int i = 0; i < n1; i++) L[i] = arr[left + i];
        for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
        int i = 0, j = 0, k = left;
        while (i < n1 && j < n2) {
            if (L[i].degree >= R[j].degree) {
                arr[k] = L[i];
                i++;
            } else {
                arr[k] = R[j];
                j++;
            }
            k++;
        }
        while (i < n1) { arr[k] = L[i]; i++; k++; }
        while (j < n2) { arr[k] = R[j]; j++; k++; }
        delete[] L;
        delete[] R;
    }
    void mergeSortUsers(SortableUser arr[], int left, int right) {
        if (left < right) {
            int mid = left + (right - left) / 2;
            mergeSortUsers(arr, left, mid);
            mergeSortUsers(arr, mid + 1, right);
            mergeUsers(arr, left, mid, right);
        }
    }
    void dfsRecursive(int currentId, bool visited[], int componentUsers[], int& compSize) {
        int index = binarySearchById(currentId);
        if (index == -1 || visited[index]) return;
        visited[index] = true;
        componentUsers[compSize++] = currentId;
        Node* temp = getNeighbors(currentId);
        while (temp != NULL) {
            int neighborId = temp->data;
            int nIndex = binarySearchById(neighborId);
            if (nIndex != -1 && !visited[nIndex]) {
                dfsRecursive(neighborId, visited, componentUsers, compSize);
            }
            temp = temp->next;
        }
    }
public:
    Graph() { count = 0; }
    ~Graph() {
        for (int i = 0; i < count; i++) {
            Node* temp = users[i].head;
            while (temp != NULL) {
                Node* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }
    int linearSearchById(int id) {
        for (int i = 0; i < count; i++) {
            if (users[i].id == id) return i;
        }
        return -1;
    }
    int binarySearchById(int id) {
        int low = 0, high = count - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (users[mid].id == id) return mid;
            else if (users[mid].id < id) low = mid + 1;
            else high = mid - 1;
        }
        return -1;
    }
    int linearSearchByName(char name[]) {
        for (int i = 0; i < count; i++) {
            if (sameString(users[i].name, name)) return i;
        }
        return -1;
    }
    void addUser(int id, char name[], bool showMsg = true) {
        if (count == MAX) { if (showMsg) cout << "Network is full\n"; return; }
        if (linearSearchById(id) != -1) { if (showMsg) cout << "User ID already exists\n"; return; }
        int i = count - 1;
        while (i >= 0 && users[i].id > id) {
            users[i + 1] = users[i];
            i--;
        }
        users[i + 1].id = id;
        copyString(users[i + 1].name, name);
        users[i + 1].head = NULL;
        users[i + 1].degree = 0;
        count++;
        if (showMsg) cout << "User added\n";
    }
    void removeUser(int id) {
        int index = binarySearchById(id);
        if (index == -1) { cout << "User not found\n"; return; }
        Node* temp = users[index].head;
        while (temp != NULL) {
            Node* del = temp;
            temp = temp->next;
            delete del;
        }
        for (int i = 0; i < count; i++) {
            if (i != index) deleteEdge(i, id);
        }
        for (int i = index; i < count - 1; i++) {
            users[i] = users[i + 1];
        }
        count--;
        cout << "User removed\n";
    }
    void addConnection(int a, int b, bool showMsg = true) {
        if (a == b) { if (showMsg) cout << "Cannot connect a user with itself\n"; return; }
        int ia = binarySearchById(a);
        int ib = binarySearchById(b);
        if (ia == -1 || ib == -1) { if (showMsg) cout << "One or both users not found\n"; return; }
        if (isConnected(ia, b)) { if (showMsg) cout << "Already friends\n"; return; }
        insertEdge(ia, b);
        insertEdge(ib, a);
        if (showMsg) cout << "Connection added\n";
    }
    void removeConnection(int a, int b) {
        int ia = binarySearchById(a);
        int ib = binarySearchById(b);
        if (ia == -1 || ib == -1) { cout << "One or both users not found\n"; return; }
        if (!isConnected(ia, b)) { cout << "They are not friends\n"; return; }
        deleteEdge(ia, b);
        deleteEdge(ib, a);
        cout << "Connection removed\n";
    }
    int getDegree(int id) {
        int index = binarySearchById(id);
        if (index == -1) return -1;
        return users[index].degree;
    }
    int mutualFriends(int a, int b) {
        int ia = binarySearchById(a);
        int ib = binarySearchById(b);
        if (ia == -1 || ib == -1) { cout << "One or both users not found\n"; return 0; }
        Node* p = users[ia].head;
        Node* q = users[ib].head;
        int total = 0;
        cout << "Mutual friends: ";
        while (p != NULL && q != NULL) {
            if (p->data == q->data) {
                int pos = binarySearchById(p->data);
                cout << users[pos].name << "(" << p->data << ") ";
                total++;
                p = p->next;
                q = q->next;
            } else if (p->data < q->data) {
                p = p->next;
            } else {
                q = q->next;
            }
        }
        if (total == 0) cout << "none";
        cout << "\nTotal = " << total << "\n";
        return total;
    }
    void showFriends(int id) {
        int index = binarySearchById(id);
        if (index == -1) { cout << "User not found\n"; return; }
        cout << users[index].name << " is friends with: ";
        Node* temp = users[index].head;
        if (temp == NULL) cout << "nobody";
        while (temp != NULL) {
            int pos = binarySearchById(temp->data);
            cout << users[pos].name << "(" << temp->data << ") ";
            temp = temp->next;
        }
        cout << "\n";
    }
    void showAllUsers() {
        if (count == 0) { cout << "No users\n"; return; }
        cout << "ID\tName\t\tConnections\n";
        for (int i = 0; i < count; i++) {
            cout << users[i].id << "\t" << users[i].name << "\t\t" << users[i].degree << "\n";
        }
    }
    void searchUserById(int id, int type) {
        int index = (type == 1) ? linearSearchById(id) : binarySearchById(id);
        if (index == -1) cout << "User not found\n";
        else cout << "Found: " << users[index].name << " (ID " << users[index].id << ") with " << users[index].degree
                  << " connections\n";
    }
    void searchUserByName(char name[]) {
        int index = linearSearchByName(name);
        if (index == -1) cout << "User not found\n";
        else cout << "Found: " << users[index].name << " (ID " << users[index].id << ") with " << users[index].degree
                  << " connections\n";
    }
    int getUserCount() { return count; }
    int userExists(int id) { return binarySearchById(id) != -1; }
    int getUserIdAt(int index) { return users[index].id; }
    char* getUserNameAt(int index) { return users[index].name; }
    Node* getNeighbors(int id) {
        int index = binarySearchById(id);
        if (index == -1) return NULL;
        return users[index].head;
    }
    void dfsTraversal(int startId) {
        int index = binarySearchById(startId);
        if (index == -1) { cout << "Start user not found.\n"; return; }
        bool visited[MAX] = {false};
        int stack[MAX];
        int top = -1;
        cout << "DFS Traversal starting from " << users[index].name << " (ID " << startId << "): ";
        stack[++top] = startId;
        while (top >= 0) {
            int currId = stack[top--];
            int currIdx = binarySearchById(currId);
            if (currIdx != -1 && !visited[currIdx]) {
                visited[currIdx] = true;
                cout << users[currIdx].name << "(" << currId << ") ";
                Node* temp = users[currIdx].head;
                int nList[MAX];
                int nCnt = 0;
                while (temp != NULL) {
                    int nIdx = binarySearchById(temp->data);
                    if (nIdx != -1 && !visited[nIdx]) {
                        nList[nCnt++] = temp->data;
                    }
                    temp = temp->next;
                }
                for (int j = nCnt - 1; j >= 0; j--) {
                    stack[++top] = nList[j];
                }
            }
        }
        cout << "\n";
    }
    void findConnectedComponents() {
        if (count == 0) { cout << "No users in the network.\n"; return; }
        bool visited[MAX] = {false};
        int componentCount = 0;
        cout << "\n===== COMMUNITY DETECTION (CONNECTED COMPONENTS) =====\n";
        for (int i = 0; i < count; i++) {
            if (!visited[i]) {
                componentCount++;
                int componentUsers[MAX];
                int compSize = 0;
                dfsRecursive(users[i].id, visited, componentUsers, compSize);
                cout << "\nCommunity " << componentCount << " (Size: " << compSize << " users):\n Members: ";
                for (int j = 0; j < compSize; j++) {
                    int uIndex = binarySearchById(componentUsers[j]);
                    cout << users[uIndex].name << "(" << componentUsers[j] << ") ";
                }
                cout << "\n";
            }
        }
        cout << "\nTotal Communities Found: " << componentCount << "\n";
    }
    void showInfluentialUsers(int k) {
        if (count == 0) { cout << "No users in network.\n"; return; }
        SortableUser* sUsers = new SortableUser[count];
        for (int i = 0; i < count; i++) {
            sUsers[i].id = users[i].id;
            copyString(sUsers[i].name, users[i].name);
            sUsers[i].degree = users[i].degree;
        }
        mergeSortUsers(sUsers, 0, count - 1);
        cout << "\n===== TOP " << k << " INFLUENTIAL USERS =====\n";
        cout << "Rank\tID\tName\t\tConnections\n";
        int limit = (k < count) ? k : count;
        for (int i = 0; i < limit; i++) {
            cout << (i + 1) << "\t" << sUsers[i].id << "\t" << sUsers[i].name << "\t\t" << sUsers[i].degree << "\n";
        }
        delete[] sUsers;
    }
    void sortTrendingTopics(Topic topics[], int n) {
        if (n <= 1) return;
        class TopicSorter {
        public:
            static void merge(Topic arr[], int left, int mid, int right) {
                int n1 = mid - left + 1;
                int n2 = right - mid;
                Topic* L = new Topic[n1];
                Topic* R = new Topic[n2];
                for (int i = 0; i < n1; i++) L[i] = arr[left + i];
                for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
                int i = 0, j = 0, k = left;
                while (i < n1 && j < n2) {
                    if (L[i].frequency >= R[j].frequency) {
                        arr[k] = L[i]; i++;
                    } else {
                        arr[k] = R[j]; j++;
                    }
                    k++;
                }
                while (i < n1) { arr[k] = L[i]; i++; k++; }
                while (j < n2) { arr[k] = R[j]; j++; k++; }
                delete[] L;
                delete[] R;
            }
            static void sort(Topic arr[], int left, int right) {
                if (left < right) {
                    int mid = left + (right - left) / 2;
                    sort(arr, left, mid);
                    sort(arr, mid + 1, right);
                    merge(arr, left, mid, right);
                }
            }
        };
        TopicSorter::sort(topics, 0, n - 1);
    }
    void loadSampleData() {
        char names[16][30] = {"Aman", "Riya", "Karan", "Neha", "Rohan", "Simran", "Arjun", "Pooja",
                              "Vikas", "Sneha", "Manav", "Divya", "Tarun", "Isha", "Yash", "Kavya"};
        for (int i = 0; i < 16; i++) {
            addUser(i + 1, names[i], false);
        }
        addConnection(1, 2, false);
        addConnection(1, 3, false);
        addConnection(2, 3, false);
        addConnection(2, 4, false);
        addConnection(3, 5, false);
        addConnection(4, 5, false);
        addConnection(5, 6, false);
        addConnection(7, 8, false);
        addConnection(7, 9, false);
        addConnection(8, 9, false);
        addConnection(9, 10, false);
        addConnection(10, 11, false);
        addConnection(12, 13, false);
        addConnection(13, 14, false);
        addConnection(14, 15, false);
        addConnection(15, 16, false);
        addConnection(12, 16, false);
    }
};

class SimpleQueue {
private:
    int data[MAX];
    int frontIndex;
    int rearIndex;
    int itemCount;
public:
    SimpleQueue() {
        frontIndex = 0;
        rearIndex = -1;
        itemCount = 0;
    }
    bool isEmpty() {
        return itemCount == 0;
    }
    bool isFull() {
        return itemCount == MAX;
    }
    void enqueue(int value) {
        if (isFull()) return;
        rearIndex = (rearIndex + 1) % MAX;
        data[rearIndex] = value;
        itemCount++;
    }
    int dequeue() {
        if (isEmpty()) return -1;
        int value = data[frontIndex];
        frontIndex = (frontIndex + 1) % MAX;
        itemCount--;
        return value;
    }
};

void bfsTraversal(Graph& g, int startId) {
    int startIndex = g.binarySearchById(startId);
    if (startIndex == -1) {
        cout << "Start user not found.\n";
        return;
    }
    bool visited[MAX] = {false};
    SimpleQueue q;
    visited[startIndex] = true;
    q.enqueue(startId);
    cout << "BFS Traversal starting from " << g.getUserNameAt(startIndex)
         << " (ID " << startId << "): ";
    while (!q.isEmpty()) {
        int currentId = q.dequeue();
        int currentIndex = g.binarySearchById(currentId);
        cout << g.getUserNameAt(currentIndex) << "(" << currentId << ") ";
        Node* temp = g.getNeighbors(currentId);
        while (temp != NULL) {
            int neighborIndex = g.binarySearchById(temp->data);
            if (neighborIndex != -1 && !visited[neighborIndex]) {
                visited[neighborIndex] = true;
                q.enqueue(temp->data);
            }
            temp = temp->next;
        }
    }
    cout << "\n";
}

int performBFS(Graph& g, int startId, int distance[], int parent[]) {
    int count = g.getUserCount();
    for (int i = 0; i < MAX; i++) {
        distance[i] = -1;
        parent[i] = -1;
    }
    int startIndex = g.binarySearchById(startId);
    if (startIndex == -1) return 0;
    SimpleQueue q;
    distance[startIndex] = 0;
    q.enqueue(startId);
    while (!q.isEmpty()) {
        int currentId = q.dequeue();
        int currentIndex = g.binarySearchById(currentId);
        Node* temp = g.getNeighbors(currentId);
        while (temp != NULL) {
            int neighborIndex = g.binarySearchById(temp->data);
            if (neighborIndex != -1 && distance[neighborIndex] == -1) {
                distance[neighborIndex] = distance[currentIndex] + 1;
                parent[neighborIndex] = currentId;
                q.enqueue(temp->data);
            }
            temp = temp->next;
        }
    }
    return count;
}

void shortestConnectionPath(Graph& g, int sourceId, int destinationId) {
    int distance[MAX], parent[MAX];
    if (g.binarySearchById(destinationId) == -1) {
        cout << "Destination user not found.\n";
        return;
    }
    if (performBFS(g, sourceId, distance, parent) == 0) {
        cout << "Source user not found.\n";
        return;
    }
    int destinationIndex = g.binarySearchById(destinationId);
    if (distance[destinationIndex] == -1) {
        cout << "No connection path exists between these users.\n";
        return;
    }
    int path[MAX];
    int pathSize = 0;
    int currentId = destinationId;
    while (currentId != -1 && pathSize < MAX) {
        path[pathSize++] = currentId;
        int currentIndex = g.binarySearchById(currentId);
        if (currentIndex == -1) break;
        currentId = parent[currentIndex];
    }
    cout << "Shortest path: ";
    for (int i = pathSize - 1; i >= 0; i--) {
        int index = g.binarySearchById(path[i]);
        cout << g.getUserNameAt(index) << "(" << path[i] << ")";
        if (i != 0) cout << " -> ";
    }
    cout << "\nDegrees of separation: " << distance[destinationIndex] << "\n";
}

void usersWithinDistanceK(Graph& g, int startId, int k) {
    if (k < 0) {
        cout << "Distance cannot be negative.\n";
        return;
    }
    int distance[MAX], parent[MAX];
    if (performBFS(g, startId, distance, parent) == 0) {
        cout << "User not found.\n";
        return;
    }
    cout << "Users within distance " << k << " from " << startId << ":\n";
    bool found = false;
    for (int i = 0; i < g.getUserCount(); i++) {
        if (distance[i] > 0 && distance[i] <= k) {
            cout << g.getUserNameAt(i) << " (ID " << g.getUserIdAt(i)
                 << ") - distance " << distance[i] << "\n";
            found = true;
        }
    }
    if (!found) cout << "No other users found within this distance.\n";
}

int countCommonFriends(Graph& g, int firstId, int secondId) {
    int total = 0;
    Node* first = g.getNeighbors(firstId);
    while (first != NULL) {
        Node* second = g.getNeighbors(secondId);
        while (second != NULL) {
            if (first->data == second->data) total++;
            second = second->next;
        }
        first = first->next;
    }
    return total;
}

void suggestFriends(Graph& g, int userId) {
    int distance[MAX], parent[MAX];
    if (performBFS(g, userId, distance, parent) == 0) {
        cout << "User not found.\n";
        return;
    }
    cout << "Friend suggestions for user " << userId << ":\n";
    bool found = false;
    for (int i = 0; i < g.getUserCount(); i++) {
        if (distance[i] == 2) {
            int suggestedId = g.getUserIdAt(i);
            int mutual = countCommonFriends(g, userId, suggestedId);
            cout << g.getUserNameAt(i) << " (ID " << suggestedId
                 << ") - " << mutual << " mutual friend(s)\n";
            found = true;
        }
    }
    if (!found) cout << "No friend suggestions available.\n";
}

void displayMenu() {
    clearScreen();
    const string RESET   = "\033[0m";
    const string BOLD    = "\033[1m";
    const string CYAN    = "\033[36m";
    const string YELLOW  = "\033[33m";
    const string GREEN   = "\033[32m";
    const string MAGENTA = "\033[35m";
    const string RED     = "\033[31m";
    cout << CYAN << "=====================================================\n" << RESET;
    cout << CYAN << "||" << RESET << BOLD << YELLOW << "             SOCIAL NETWORK ANALYZER             " << RESET << CYAN << "||\n" << RESET;
    cout << CYAN << "=====================================================\n" << RESET;
    cout << "1. Add user\n";
    cout << "2. Remove user\n";
    cout << "3. Add connection\n";
    cout << "4. Remove connection\n";
    cout << "5. Show all users\n";
    cout << "6. Show friends of a user\n";
    cout << "7. Connection count of a user\n";
    cout << "8. Mutual friends\n";
    cout << "9. Search user by ID\n";
    cout << "10. Search user by name\n";
    cout << "11. DFS Traversal\n";
    cout << "12. Detect Communities (Connected Components)\n";
    cout << "13. Show Top Influential Users\n";
    cout << "14. BFS Traversal\n";
    cout << "15. Find Shortest Connection Path\n";
    cout << "16. Show Users Within Distance K\n";
    cout << "17. Friend Suggestions\n";
    cout << "18. Add post\n";
    cout << "19. View user posts\n";
    cout << "20. Delete post\n";
    cout << "21. Search hashtag/topic\n";
    cout << "22. Show trending topics\n";
    cout << "23. Exit\n";   
    cout << CYAN << "=====================================================\n" << RESET;
}

int main() {
    Graph g;
    PostManager postManager;
    g.loadSampleData();
    int choice, a, b, type;
    char name[30];
    char postText[200];
    char hashtag[30];
    do {
        displayMenu();
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
        }
        clearScreen();
        if (choice == 1) {
            cout << "===== ADD USER =====\n";
            cout << "Enter ID: "; cin >> a;
            cout << "Enter name: "; cin >> name;
            g.addUser(a, name);
            pauseScreen();
        }
        else if (choice == 2) {
            cout << "===== REMOVE USER =====\n";
            cout << "Enter ID: "; cin >> a;
            g.removeUser(a);
            pauseScreen();
        }
        else if (choice == 3) {
            cout << "===== ADD CONNECTION =====\n";
            cout << "Enter two IDs: "; cin >> a >> b;
            g.addConnection(a, b);
            pauseScreen();
        }
        else if (choice == 4) {
            cout << "===== REMOVE CONNECTION =====\n";
            cout << "Enter two IDs: "; cin >> a >> b;
            g.removeConnection(a, b);
            pauseScreen();
        }
        else if (choice == 5) {
            cout << "===== ALL USERS =====\n";
            g.showAllUsers();
            pauseScreen();
        }
        else if (choice == 6) {
            cout << "===== SHOW FRIENDS =====\n";
            cout << "Enter ID: "; cin >> a;
            g.showFriends(a);
            pauseScreen();
        }
        else if (choice == 7) {
            cout << "===== CONNECTION COUNT =====\n";
            cout << "Enter ID: "; cin >> a;
            b = g.getDegree(a);
            if (b == -1) cout << "User not found\n";
            else cout << "Connections = " << b << "\n";
            pauseScreen();
        }
        else if (choice == 8) {
            cout << "===== MUTUAL FRIENDS =====\n";
            cout << "Enter two IDs: "; cin >> a >> b;
            g.mutualFriends(a, b);
            pauseScreen();
        }
        else if (choice == 9) {
            cout << "===== SEARCH USER BY ID =====\n";
            cout << "Enter ID: "; cin >> a;
            cout << "1. Linear search 2. Binary search: "; cin >> type;
            g.searchUserById(a, type);
            pauseScreen();
        }
        else if (choice == 10) {
            cout << "===== SEARCH USER BY NAME =====\n";
            cout << "Enter name: "; cin >> name;
            g.searchUserByName(name);
            pauseScreen();
        }
        else if (choice == 11) {
            cout << "===== DFS TRAVERSAL =====\n";
            cout << "Enter Start User ID for DFS: "; cin >> a;
            g.dfsTraversal(a);
            pauseScreen();
        }
        else if (choice == 12) {
            g.findConnectedComponents();
            pauseScreen();
        }
        else if (choice == 13) {
            cout << "===== TOP INFLUENTIAL USERS =====\n";
            cout << "Enter value of K (top K influencers): "; cin >> a;
            g.showInfluentialUsers(a);
            pauseScreen();
        }
        else if (choice == 14) {
            cout << "===== BFS TRAVERSAL =====\n";
            cout << "Enter Start User ID for BFS: "; cin >> a;
            bfsTraversal(g, a);
            pauseScreen();
        }
        else if (choice == 15) {
            cout << "===== SHORTEST CONNECTION PATH =====\n";
            cout << "Enter source and destination user IDs: "; cin >> a >> b;
            shortestConnectionPath(g, a, b);
            pauseScreen();
        }
        else if (choice == 16) {
            cout << "===== USERS WITHIN DISTANCE K =====\n";
            cout << "Enter user ID and maximum distance K: "; cin >> a >> b;
            usersWithinDistanceK(g, a, b);
            pauseScreen();
        }
        else if (choice == 17) {
            cout << "===== FRIEND SUGGESTIONS =====\n";
            cout << "Enter user ID: "; cin >> a;
            suggestFriends(g, a);
            pauseScreen();
        }
        else if (choice == 18) {
            cout << "===== ADD POST =====\n";
            cout << "Enter user ID: "; cin >> a;
            if (!g.userExists(a)) {
                cout << "User not found. Add the user first.\n";
                pauseScreen();
            }
            else {
                cout << "Enter post text (include hashtags like #DSA):\n";
                cin.ignore(10000, '\n');
                cin.getline(postText, 200);
                postManager.addPost(a, postText);
                cout << "\nPress Enter to continue...";
                cin.get();
            }
        }
        else if (choice == 19) {
            cout << "===== VIEW USER POSTS =====\n";
            cout << "Enter user ID: "; cin >> a;
            if (!g.userExists(a)) cout << "User not found.\n";
            else postManager.showPosts(a);
            pauseScreen();
        }
        else if (choice == 20) {
            cout << "===== DELETE POST =====\n";
            cout << "Enter user ID and post ID: "; cin >> a >> b;
            if (!g.userExists(a)) cout << "User not found.\n";
            else postManager.deletePost(a, b);
            pauseScreen();
        }
        else if (choice == 21) {
            cout << "===== SEARCH HASHTAG/TOPIC =====\n";
            cout << "Enter hashtag/topic (example #DSA): "; cin >> hashtag;
            postManager.searchTopic(hashtag);
            pauseScreen();
        }
        else if (choice == 22) {
            Topic allTopics[500];
            int n = postManager.getTrendingTopics(allTopics);
            if (n == 0) cout << "No hashtags have been used yet.\n";
            else {
                g.sortTrendingTopics(allTopics, n);
                cout << "===== TRENDING TOPICS =====\n";
                cout << "Hashtag\t\tFrequency\n";
                for (int i = 0; i < n; i++)
                    cout << "#" << allTopics[i].tag << "\t\t" << allTopics[i].frequency << "\n";
            }
            pauseScreen();
        }
        else if (choice == 23) {
            cout << "Exiting...\n";
        }
        else {
            cout << "Invalid choice\n";
            pauseScreen();
        }
    } while (choice != 23);
    return 0;
}
