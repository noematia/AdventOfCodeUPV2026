#ifndef BST_H
#define BST_H

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

// @brief Represents type of Node (AT coordinates, FROM node, BETWEEN two nodes)
enum Type {
    AT,
    FROM,
    BETWEEN,
    VOID,
};

// @brief Node used for BST
class Node{
    public:
        string data;    // id of node
        Type t;         // type of node
        long long x;    // coordinates of node, or distance if FROM type before evaluating
        long long y;    // coordinates of node, or distance if FROM type before evaluating
        string p1;      // string for id of parent 
        string p2;      // string for id of parent 2
        Node* left;     // pointer to next node, parent node if FROM type or first node if BETWEEN type. nullptr otherwise
        Node* right;    // pointer to next node, second node if BETWEEN type. nullptr otherwise

        /**@brief Constructor for Node
        @param data string for id of node
        @param t Type of node
        @param x coordinates of node, or distance if FROM type before evaluating
        @param y coordinates of node, or distance if FROM type before evaluating
        @param p1 string for id of parent 1
        @param p2 string for id of parent 2
        @param left pointer to next node, parent node if FROM type or first node if BETWEEN type. nullptr otherwise
        @param right pointer to next node, second node if BETWEEN type. nullptr otherwise
        */
        Node(string data, Type t, long long x, long long y, string p1 = "", string p2 = "",Node* left = nullptr, Node* right = nullptr){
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

// Binary tree data structure
class BST{
    private:
        Node* root; // Pointer to tree root

        /* @brief recursive helper to destroy the tree
           @param Node pointer to Node where it starts to delete, used for recursivity*/  
        void destroyer(Node* node){
            if(node != nullptr){
                destroyer(node->left);
                destroyer(node->right);
                delete node;
            }
        }
        
        /* @brief Evaluates coordinates of every node based on type in post order
           @param Node pointer to current node */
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
        /* @brief helper function to print tree
           @param r pointer to current node
           @param out string that gets modified to contain printed tree
           @param space value used to generate spaces when printing to see which are the sons*/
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

        /*@brief finds a specific node in a pool
          @param p pool vector that contains all nodes
          @param name id of node to find
          @returns pointer to node
          @throws runtime_error if node is not found*/
        Node* find(const vector<Node*>& p, const string& name) const {
            for(int i = 0; i < p.size(); i++){
                if(p[i]->data == name){
                    return p[i];
                }
            }
            throw runtime_error("Location not Found");
        }

        /*@brief recursive helper function that inserts all nodes from a vector into a tree
          @param name id of current node to evaluate
          @param p pool vector that contains every node to insert
          @returns pointer to node, used for recursivity
          @throws runtime_error if a node is requested but not found in pool*/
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

        // @brief Default constructor, creates empty tree
        BST(){
            this->root = nullptr;
        }    

        /* @brief Creates tree with an specified root
           @param root Pointer to root of tree*/
        BST(Node* root){
            this->root = root;
        }

        // @brief Destroyer function of tree
        ~BST(){
            destroyer(root);
        }
        
        /* @brief Builds tree starting from a node based on nodes found in vector pool
           @param name id of root node
           @param p vector pool that contains all nodes
           @note If a tree already exists, it destroys it and builds a new one
           @throws runtime_error if node is requested but not found in pool*/ 
        void build(const string& name, const vector<Node*>& p){
            destroyer(root);
            root = insert(name,p);
        }

        // @brief Solves coordinates of every node
        void solve(){
            evalType(root);
        }

        /*@brief Prints root node data
          @returns string with root data*/
        string printRoot() const {
            if(root != nullptr){
                return root->data + ": " + to_string(root->x) + "," + to_string(root->y);
            }
            return "NULL";
        }

        /*@brief Prints entire tree
          @returns string with tree data*/
        string printTree() const {
            string out = "";
            printTree(root,out);
            return out;
        }
        //@brief overload of operator << to print tree with stream
        friend std::ostream& operator<<(std::ostream &out, const BST &tree){
            return out << tree.printTree();
        }

};

#endif