#include <iostream>
#include <iomanip>
using namespace std;

struct Bagasi{
    int flightTime;
    float berat;
};

struct TreeNode{
    Bagasi data;
    TreeNode *left;
    TreeNode *right;
};

TreeNode* root = NULL;

TreeNode* createTreeNode(Bagasi b){
    TreeNode* newNode = new TreeNode;

    newNode->data = b;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

bool validFlightTime(int ft){

    int jam = ft / 100;
    int menit = ft % 100;

    return (jam >= 0 &&
            jam <= 23 &&
            menit >= 0 &&
            menit <= 59);
}

bool isFlightExist(TreeNode* root, int flightTime){

    if(root == NULL)
        return false;

    if(root->data.flightTime == flightTime)
        return true;

    if(flightTime < root->data.flightTime)
        return isFlightExist(root->left, flightTime);

    return isFlightExist(root->right, flightTime);
}

void insertBagasi(TreeNode* &root, Bagasi b){

    if(root == NULL){
        root = createTreeNode(b);
        return;
    }

    if(b.flightTime < root->data.flightTime)
        insertBagasi(root->left, b);
    else
        insertBagasi(root->right, b);
}

void printBagasi(Bagasi b){

    cout << "[Flight:"
         << setfill('0')
         << setw(4)
         << b.flightTime
         << "|Berat:"
         << fixed
         << setprecision(1)
         << b.berat
         << "kg]";
}

void inorderDisplay(TreeNode* root){

    if(root == NULL)
        return;

    inorderDisplay(root->left);

    cout << " -> ";
    printBagasi(root->data);
    cout << endl;

    inorderDisplay(root->right);
}

void destroyTree(TreeNode* &root){

    if(root == NULL)
        return;

    destroyTree(root->left);
    destroyTree(root->right);

    delete root;
    root = NULL;
}

struct QueueNode{
    Bagasi data;
    QueueNode *next;
};

struct Queue{
    QueueNode *front;
    QueueNode *rear;
};

Queue conveyor;

void initQueue(){

    conveyor.front = NULL;
    conveyor.rear = NULL;
}

bool queueEmpty(){

    return conveyor.front == NULL;
}

void enqueue(Bagasi b){

    QueueNode *newNode = new QueueNode;

    newNode->data = b;
    newNode->next = NULL;

    if(conveyor.front == NULL){

        conveyor.front = newNode;
        conveyor.rear = newNode;
    }
    else{

        conveyor.rear->next = newNode;
        conveyor.rear = newNode;
    }
}

Bagasi dequeue(){

    QueueNode *temp = conveyor.front;

    Bagasi b = temp->data;

    conveyor.front = conveyor.front->next;

    if(conveyor.front == NULL)
        conveyor.rear = NULL;

    delete temp;

    return b;
}

void displayQueue(){

    cout << "\n--- Isi Antrian Konveyor ---\n";

    if(queueEmpty()){
        cout << "(Queue Kosong)\n";
        return;
    }

    QueueNode *current = conveyor.front;

    while(current != NULL){

        cout << " -> ";
        printBagasi(current->data);
        cout << endl;

        current = current->next;
    }
}

struct StackNode{
    Bagasi data;
    StackNode *next;
};

struct Stack{
    StackNode *top;
};

Stack overweight;

void initStack(){

    overweight.top = NULL;
}

bool stackEmpty(){

    return overweight.top == NULL;
}

void push(Bagasi b){

    StackNode *newNode = new StackNode;

    newNode->data = b;
    newNode->next = overweight.top;

    overweight.top = newNode;
}

Bagasi pop(){

    StackNode *temp = overweight.top;

    Bagasi b = temp->data;

    overweight.top = overweight.top->next;

    delete temp;

    return b;
}

void displayStack(){

    cout << "\n--- Area Overweight ---\n";

    if(stackEmpty()){
        cout << "(Stack Kosong)\n";
        return;
    }

    StackNode *current = overweight.top;

    while(current != NULL){

        cout << "[TOP] ";
        printBagasi(current->data);
        cout << endl;

        current = current->next;
    }
}

void clearStack(){

    while(!stackEmpty()){
        pop();
    }
}

void transferToQueue(TreeNode* root){

    if(root == NULL)
        return;

    transferToQueue(root->left);

    enqueue(root->data);

    transferToQueue(root->right);
}

void menuCheckIn(){

    Bagasi b;

    cout << "\n=== Check In Bagasi ===\n";

    while(true){

        cout << "Flight Time (HHMM): ";
        cin >> b.flightTime;

        if(!validFlightTime(b.flightTime)){
            cout << "Flight Time tidak valid!\n";
            continue;
        }

        if(isFlightExist(root,b.flightTime)){
            cout << "Flight Time harus unik!\n";
            continue;
        }

        break;
    }

    while(true){

        cout << "Berat Bagasi: ";
        cin >> b.berat;

        if(b.berat <= 0){
            cout << "Berat harus lebih dari 0!\n";
            continue;
        }

        break;
    }

    insertBagasi(root,b);

    cout << "Data berhasil disimpan ke PTB.\n";
}

void menuLihatPTB(){

    cout << "\n=== Database Bagasi ===\n";

    if(root == NULL){
        cout << "(PTB Kosong)\n";
        return;
    }

    inorderDisplay(root);
}

void menuTransfer(){

    cout << "\n=== Loading Konveyor ===\n";

    if(root == NULL){
        cout << "PTB kosong.\n";
        return;
    }

    transferToQueue(root);

    destroyTree(root);

    cout << "Semua data berhasil dipindahkan ke Queue.\n";
}

void menuXRay(){

    cout << "\n=== Scanning X-Ray ===\n";

    if(queueEmpty()){
        cout << "Queue kosong.\n";
        return;
    }

    while(!queueEmpty()){

        Bagasi b = dequeue();

        printBagasi(b);

        if(b.berat > 9.3){

            cout << " -> OVERWEIGHT\n";
            push(b);
        }
        else{

            cout << " -> AMAN\n";
        }
    }
}

void menuManualCheck(){

    cout << "\n=== Pemeriksaan Manual ===\n";

    if(stackEmpty()){
        cout << "Tidak ada bagasi overweight.\n";
        return;
    }

    while(!stackEmpty()){

        Bagasi b = pop();

        cout << "Memeriksa ";
        printBagasi(b);
        cout << endl;
    }

    cout << "Semua bagasi selesai diperiksa.\n";
}

int main(){

    initQueue();
    initStack();

    int pilihan;

    do{

        cout << "\n==============================\n";
        cout << " Sistem Keamanan Bandara\n";
        cout << "==============================\n";
        cout << "1. Check-In Bagasi\n";
        cout << "2. Lihat Database Bagasi\n";
        cout << "3. Pindahkan ke Konveyor\n";
        cout << "4. Lihat Antrian Konveyor\n";
        cout << "5. Proses X-Ray\n";
        cout << "6. Lihat Tumpukan Overweight\n";
        cout << "7. Pemeriksaan Manual\n";
        cout << "0. Keluar\n";
        cout << "Pilihan : ";
        cin >> pilihan;

        switch(pilihan){

            case 1:
                menuCheckIn();
                break;

            case 2:
                menuLihatPTB();
                break;

            case 3:
                menuTransfer();
                break;

            case 4:
                displayQueue();
                break;

            case 5:
                menuXRay();
                break;

            case 6:
                displayStack();
                break;

            case 7:
                menuManualCheck();
                break;

            case 0:

                destroyTree(root);
                clearStack();

                cout << "Program selesai.\n";
                break;

            default:
                cout << "Pilihan tidak tersedia.\n";
        }

    }while(pilihan != 0);

    return 0;
}
