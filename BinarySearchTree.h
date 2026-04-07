#ifndef BST_H
#define BST_H
#include <cstddef>
#include <iostream>

struct Node{
    int data;
    Node* left;
    Node* right;

    Node(int x){
        data = x;
        left = nullptr;
        right = nullptr;
    }
};

class BinarySearchTree{
    Node* root;

    Node* search_helper(Node* r, int x){
        if (r == nullptr){
            return nullptr;
        }
        else{
            if (r->data == x){
                return r;
            }
            else{
                if (x < r->data){
                    return search_helper(r->left, x);
                }
                else{
                    return search_helper(r->right, x);
                }
            }
        }
    }

    Node* insert_helper(Node* root, int value) {
        if (root == nullptr) {
            root = new Node(value);
        } else {
            if (value < root->data) {
                root->left = insert_helper(root->left, value);
            } else {
                root->right = insert_helper(root->right, value);
            }
        }
        return root;
    }

    void traverse_helper(Node* root){
        if (root != nullptr){
            traverse_helper(root->left);
            std::cout << root->data << " ";
            traverse_helper(root->right);
        }
    }

    Node* max_helper(Node* root){
        if (root == nullptr){
            return nullptr;
        }
        else{
            if (root->right == nullptr){
                return root;
            }
            else{
                return max_helper(root->right);
            }
        }
    }
    
    void copy_helper(Node* root){
        if (root != nullptr){
            insert(root->data);
            copy_helper(root->left);
            copy_helper(root->right);
        }
    }


public:
    BinarySearchTree(){
        root = nullptr;
    }

    BinarySearchTree(const BinarySearchTree& other){
        // Your code here
        copy_helper(other.root);
    }

    void insert(int x){
        root = insert_helper(root,x);
    }

    void traverse(){
        // Your code here
        traverse_helper(root);
    }

    Node* search(int x){
        return search_helper(root, x);
    }

    Node* min(){
        Node* curr = root;

        if (curr == nullptr){
            return nullptr;
        }
        else{
            while (curr->left != nullptr){
                curr = curr->left;
            }

            return curr;
        }

    }

    Node* max(){
        // Your code here
        return max_helper(root);
    }

    Node* successor(Node* start){
        // Your code here
        if(start == nullptr){ return nullptr;}
        if(start == nullptr){return nullptr;}

        Node *temp = root;
        Node *successor = root;

        while(temp != start){
            successor = temp;
            if(temp->data < start->data){
                temp = temp->right;
            }
            else{ temp = temp->left;}
        }
        return successor;
    }

    Node* findParent(Node* start){
        if (start == nullptr){
            return nullptr;
        }
        if (start == root){
            return nullptr;
        }

        Node* temp = root;
        Node* parent = root;

        while (temp != start){
            parent = temp;
            if (start->data < temp->data){
                temp = temp->left;
            }
            else{
                temp = temp->right;
            }
        }
        return parent;
    }

    void remove(Node* node){
       // Your code here...
       if(node != nullptr){
        Node *first = findParent(node);
        Node *next = successor(node);
            if(next->data < first->data){
                next = first->left;
            }
            else{ next = first->right;}
       delete [] node;

    }
    }

    // A function to display the tree graphically
    void displayTree(Node* r, int level, int direction){
        // Don't worry about this function, just use it
        if (r != NULL){
            displayTree(r->right, level+1, 1);
            
            for (int i = 0; i < level-1; i++) {
                std::cout << "   ";
            }
            if (level > 0 ){
                if (direction == 1){
                    std::cout << " /--";
                }
                else{
                    std::cout << " \\--";
                }
            }
            std::cout << r->data;
            std::cout << std::endl;
            level++;
            
            displayTree(r->left, level, -1);
        }
    }

    // Call the function to display the tree and leave some space afterwards
    void draw(){
        displayTree(root, 0, 0);
        std::cout << std::endl << std::endl;
    }

};

#endif