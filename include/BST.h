#ifndef BST_H
#define BST_H

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

enum Type {
    AT,
    FROM,
    BETWEEN,
    VOID,
};

using namespace std;

class Node{
    public:
        string data;
        Type t;
        long long x;
        long long y;
        string p1;
        string p2;
        Node* left;
        Node* right;

        Node(string data, Type t, long long x, long long y, string p1 = "", string p2 = "",Node* left=nullptr, Node* right=nullptr){
            this->data = data;
            this->t = t;
            this->x = x;            
            this->y = y;
            this->left = left;
            this->right = right;    
            this->p1 = p1;
            this->p2 = p2;
        }
};

class BST{
    private:
        Node* root;

        void destroyer(Node* node){
            if(node != nullptr){
                destroyer(node->left);
                destroyer(node->right);
                delete node;
            }
        }

        void evalType(Node* node){
            if(node != nullptr){
                evalType(node->left);
                evalType(node->right);
                if(node->t == FROM){
                    node->x +=node->left->x;
                    node->y +=node->left->y;
                } else if(node->t == BETWEEN){
                    node->x =(node->left->x + node->right->x) / 2;
                    node->y =(node->right->y + node->left->y) / 2;
                }
            }
        }

        void printTree(Node* r, string& out, int space = 0) const {
            if(r == nullptr){
                out = "NULL";
                return;
            }

            for(int i = 0; i < space; i++){
                out += "-";
            }
            out += ">";
            out += r->data + " (" + to_string(r->x) + "," + to_string(r->y) + ") = (";
            if(r->left == nullptr){
                out += "NULL, ";
            } else {
                out += r->left->data + ", ";
            }
            if(r->right == nullptr){
                out += "NULL)\n";
            } else {
                out += r->right->data + ")\n";
            }
            if(r->left != nullptr){
                printTree(r->left,out,space+1);
            }
            if(r->right != nullptr){
                printTree(r->right,out,space+1);
            }
        }

        Node* find(const vector<Node*>& p, const string& name) const {
            for(int i = 0; i < p.size(); i++){
                if(p[i]->data == name){
                    return p[i];
                }
            }
            throw runtime_error("Location not Found");
        }

        Node* insert(const string& name, const vector<Node*>& p){
            Node* temp = find(p,name);
            Node* node = new Node(temp->data,temp->t,temp->x,temp->y,temp->p1,temp->p2);

            if(node->t == FROM){
                node->left =insert(node->p1, p);
            } else if(node->t == BETWEEN){
                node->left =insert(node->p1, p);
                node->right = insert(node->p2, p);
            }
            return node;
        }

    public:

        BST(){
            this->root = nullptr;
        }    

        BST(Node* root){
            this->root = root;
        }

        ~BST(){
            destroyer(root);
        }
        
        void build(const string& name, const vector<Node*>& p){
            destroyer(root);
            root = insert(name,p);
        }

        void solve(){
            evalType(root);
        }

        string printRoot() const {
            if(root != nullptr){
                return root->data + ": " + to_string(root->x) + "," + to_string(root->y);
            }
            return "NULL";
        }

        string printTree() const {
            string out = "";
            printTree(root,out);
            return out;
        }

        friend std::ostream& operator<<(std::ostream &out, const BST &tree){
            return out << tree.printTree();
        }

};

#endif