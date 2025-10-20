#include <iostream>
using namespace std;
struct Node {
    int score;
    Node* left;
    Node* right;
    Node(int s) : score(s), left(nullptr), right(nullptr) {}
};
Node* insertNode(Node* root, int score) {
    if (!root) return new Node(score);
    if (score < root->score)
        root->left = insertNode(root->left, score);
    else if (score > root->score)
        root->right = insertNode(root->right, score);
    else
        cout << "Skor sudah ada!\n";
    return root;
}
Node* findMinNode(Node* root) {
    while (root && root->left)
        root = root->left;
    return root;
}
Node* deleteNode(Node* root, int score) {
    if (!root) return root;
    if (score < root->score)
        root->left = deleteNode(root->left, score);
    else if (score > root->score)
        root->right = deleteNode(root->right, score);
    else {
        if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = findMinNode(root->right);
        root->score = temp->score;
        root->right = deleteNode(root->right, temp->score);
    }
    return root;
}
void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->score << " ";
    inorder(root->right);
}
int findMin(Node* root) {
    if (!root) return -1;
    while (root->left)
        root = root->left;
    return root->score;
}
int findMax(Node* root) {
    if (!root) return -1;
    while (root->right)
        root = root->right;
    return root->score;
}
int countNodes(Node* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}
int main() {
    Node* root = nullptr;
    int pilih, nilai;
    do {
        cout << "\n=== Leaderboard Game (BST) ===\n";
        cout << "1. Tambah skor\n";
        cout << "2. Hapus skor\n";
        cout << "3. Tampilkan skor (Inorder)\n";
        cout << "4. Skor tertinggi (Max)\n";
        cout << "5. Skor terendah (Min)\n";
        cout << "6. Jumlah pemain\n";
        cout << "7. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilih;
        
        if (pilih == 1) {
            cout << "Masukkan skor: ";
            cin >> nilai;
            root = insertNode(root, nilai);
        } else if (pilih == 2) {
            cout << "Masukkan skor yang ingin dihapus: ";
            cin >> nilai;
            root = deleteNode(root, nilai);
        } else if (pilih == 3) {
            cout << "Skor pemain (urutan naik): ";
            inorder(root);
            cout << "\n";
        } else if (pilih == 4) {
            cout << "Skor tertinggi: " << findMax(root) << "\n";
        } else if (pilih == 5) {
            cout << "Skor terendah : " << findMin(root) << "\n";
        } else if (pilih == 6) {
            cout << "Jumlah pemain : " << countNodes(root) << "\n";
        }
        } while (pilih != 7);
         cout << "Program selesai.\n";
    return 0;
}