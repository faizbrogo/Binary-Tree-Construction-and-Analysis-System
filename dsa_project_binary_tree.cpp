#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

Node* insert(Node* root, int val) {
    if (root == nullptr) {
        return new Node(val);
    }
    if (val < root->data) {
        root->left = insert(root->left, val);
    } else if (val > root->data) {
        root->right = insert(root->right, val);
    } else {
        cout << val << " already exists in the tree.\n";
    }
    return root;
}

bool search(Node* root, int key) {
    if (root == nullptr) return false;
    if (root->data == key) return true;
    if (key < root->data) return search(root->left, key);
    return search(root->right, key);
}

Node* findMin(Node* node) {
    while (node && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

Node* deleteNode(Node* root, int key) {
    if (root == nullptr) return nullptr;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        }
        else if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        else {
            Node* successor = findMin(root->right);
            root->data = successor->data;
            root->right = deleteNode(root->right, successor->data);
        }
    }
    return root;
}

void preorder(Node* root) {
    if (root == nullptr) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void postorder(Node* root) {
    if (root == nullptr) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

void printLeafNodes(Node* root) {
    if (root == nullptr) return;
    if (root->left == nullptr && root->right == nullptr) {
        cout << root->data << " ";
        return;
    }
    printLeafNodes(root->left);
    printLeafNodes(root->right);
}

void analyzeTree(Node* root) {
    if (root == nullptr) {
        cout << "Tree is empty. Nothing to analyze.\n";
        return;
    }

    cout << "\n--- BINARY TREE ANALYSIS ---\n";
    cout << "Root Node          : " << root->data << "\n";

    cout << "Left Subtree Nodes : ";
    if (root->left == nullptr) cout << "(none)";
    else inorder(root->left);
    cout << "\n";

    cout << "Right Subtree Nodes: ";
    if (root->right == nullptr) cout << "(none)";
    else inorder(root->right);
    cout << "\n";

    cout << "Leaf Nodes         : ";
    printLeafNodes(root);
    cout << "\n----------------------------\n";
}

void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;
    vector<int> original;
    int n, val;

    cout << "===== BINARY TREE CONSTRUCTION & ANALYSIS SYSTEM =====\n";
    cout<<"BINARY TREE CONSTRUCTION  :"<<endl;
    cout << "How many elements do you want to insert initially? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> val;
        if (search(root, val)) {
            cout << val << " already exists in the tree. Enter a different value.\n";
            i--;
            continue;
        }
        original.push_back(val);
        root = insert(root, val);
    }

    cout << "\nOriginal Elements   : ";
    if (original.empty()) cout << "(none)";
    else {
        for (int x : original) cout << x << " ";
    }

    cout << "\nConstructed BST     : ";
    if (root == nullptr) cout << "(empty)";
    else inorder(root);
    cout << "\n";

    int choice;
    do {
        cout << "\n========= MAIN MENU =========\n";
        cout << "1. Insertion\n";
        cout << "2. Deletion\n";
        cout << "3. Traversal\n";
        cout << "4. Analysis\n";
        cout << "5. Exit\n";
        cout << "Enter your choice (1-5): ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> val;
                root = insert(root, val);
                cout << "Updated BST (Inorder): ";
                inorder(root);
                cout << "\n";
                break;

            case 2:
                if (root == nullptr) {
                    cout << "Tree is empty. Nothing to delete.\n";
                    break;
                }
                cout << "Enter value to delete: ";
                cin >> val;
                if (search(root, val)) {
                    root = deleteNode(root, val);
                    cout << val << " deleted successfully.\n";
                    cout << "Updated BST (Inorder): ";
                    if (root == nullptr) cout << "(empty)";
                    else inorder(root);
                    cout << "\n";
                } else {
                    cout << val << " is not present in the tree.\n";
                }
                break;

            case 3:
                if (root == nullptr) {
                    cout << "Tree is empty. Insert elements first.\n";
                    break;
                }
                cout << "\n--- TREE TRAVERSALS ---\n";
                cout << "Preorder  (Root-L-R): ";
                preorder(root);
                cout << "\nInorder   (L-Root-R): ";
                inorder(root);
                cout << "\nPostorder (L-R-Root): ";
                postorder(root);
                cout << "\n-----------------------\n";
                break;

            case 4:
                analyzeTree(root);
                break;

            case 5:
                freeTree(root);
                cout << "Exiting system...\n";
                break;

            default:
                cout << "Invalid choice. Please select between 1 and 5.\n";
        }
    } while (choice != 5);

    return 0;
}