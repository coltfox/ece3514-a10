//linked_binary_tree.hpp
#pragma once

#include <iostream>
#include <vector>
#include <queue>
#include <deque>
#include <algorithm>

template <typename Position, typename Container>
void inorder(Position p, Container& visited);

template <typename Position, typename Container>
void breadthfirst(Position p, Container& visited);
template <typename E>
class LinkedBinaryTree{
    protected:
        class Node {
            public:
                E elem;
                Node* parent;
                Node* left{nullptr};
                Node* right{nullptr};

                Node(E e, Node* p=nullptr): elem(e), parent(p) {};
        };// end of Node class

    protected:
        Node* rt{nullptr}; // root
        int sz{0}; // size

    public:
        class Position {
            private:
                Node* node;
                friend class LinkedBinaryTree;
            public:
                // Wraps a Node* pointer 
                //(default is nullptr)
                Position(Node* nd=nullptr): node{nd} {};

                // operator (based on node pointer)
                bool operator==(Position other) const{
                    return node == other.node;
                }
                bool operator!=(Position other) const{
                    return node != other.node;
                }
                bool is_null() const{
                    return node == nullptr;
                }
                bool is_root() const{
                    return node->parent == nullptr;
                }
                bool is_external() const{
                    return node->left == nullptr && node->right == nullptr; 
                }
                E& element(){ // get reference to element
                    return node->elem;
                }
                const E& element() const{
                    return node->elem;
                }

                Position parent() const{
                    return Position(node->parent);
                }
                Position left() const{
                    return Position(node->left);
                }
                Position right() const{
                    return Position(node->right);
                }
                
                std::vector<Position> children() const{
                    std::vector<Position> result;

                    if (node->left != nullptr) {
                        result.push_back(Position(node->left));
                    }

                    if (node->right != nullptr) {
                        result.push_back(Position(node->right));
                    }

                    return result;
                }

                int num_children() const{
                    int result{0};

                    if (node->left != nullptr) result++;
                    if (node->right != nullptr) result++;

                    return result;
                }
        };  // end of Position class
        LinkedBinaryTree() = default; //tree with zero nodes
        int size() const{
            return sz;
        }
        bool empty() const{
           return sz == 0;
        }
        Position root() const{
            return Position(rt);
        }
        std::vector<Position> positions() const{
            std::vector<Position> gather;
            if (rt) inorder(Position(rt), gather);

            return gather;
        }
        void add_root(const E& e=E()){
            auto new_node = new Node{e};

            rt = new_node;

            if (sz == 0) sz = 1;
        }
        void add_left(Position p, const E& e){
            auto new_node = new Node{e, p.node};

            p.node->left = new_node;
            sz++;
        }
        void add_right(Position p, const E& e){
            auto new_node = new Node{e, p.node};

            p.node->right = new_node;
            sz++;
        }

        void erase(Position p) {
            Node* nd = p.node;

            Node* child{nd->left==nullptr ? nd->right : nd->left}; 
            
            //at most one child 
            if (child != nullptr) 
                child->parent = nd->parent; 
            //update node's parent's  
            if (nd == rt) 
                rt = child; 
            else if (nd->parent->left == nd) //left 
                nd->parent->left = child; 
            else 
                nd->parent->right = child; //right 
            sz--; 
            delete nd; 
        }

        void attach(Position p, LinkedBinaryTree& left, LinkedBinaryTree& right){
            Node* nd = p.node;

            nd->left = left.rt;
            nd->right = right.rt;

            sz += left.sz + right.sz;

            if (left.rt)
                left.rt->parent = nd;
            if (right.rt)
                right.rt->parent = nd;
            
            left.rt = right.rt = nullptr;
            left.sz = right.sz = 0;
        }
    // ------------- Rule-of-five support ----------------
    private:
        void tear_down(Node* nd){
            if (nd != nullptr) {
                tear_down(nd->left);
                tear_down(nd->right);
                delete nd;
            }
        }
        static Node* clone(Node* model){
            if (model == nullptr) return nullptr;

            Node* new_root = new Node(model->element);

            new_root->left = clone(model->left);
            if (new_root->left)
                new_root->left->parent = new_root;
            
            new_root->right = clone(model->right);
            if (new_root->right)
                new_root->right->parent = new_root;
        }

    public:
        ~LinkedBinaryTree(){
            tear_down(rt);
        }
        
        // copy constructor and copy assignment
        LinkedBinaryTree(const LinkedBinaryTree& other): sz{other.sz}, rt{clone(other.rt)} {};

        LinkedBinaryTree& operator=(const LinkedBinaryTree& other){
            if (this != &other) {
                tear_down(rt);
                rt = clone(other.rt);
                sz = other.sz;
            }

            return *this;
        }

        // move constructor and move assignment
        LinkedBinaryTree(LinkedBinaryTree&& other): sz{other.sz}, rt{other.rt} {
            other.sz = 0;
            other.rt = nullptr;
        }

        LinkedBinaryTree& operator=(LinkedBinaryTree&& other){
            if (this != &other) {
                std::swap(sz, other.sz);
                std::swap(rt, other.rt);
            }

            return *this;
        }

    // ******************* Assignment ******************* 
    private:
        // Helper functions in case you want to write
        int count_left_leaves_rec(Node* nd) const {
            if (nd == nullptr) {
                return 0;
            }

            int count = 0;

            // Check if the current node is a left leaf
            if (nd->left == nullptr && nd->right == nullptr && nd->parent != nullptr && nd->parent->left == nd) {
                count++;
            }

            return count + count_left_leaves_rec(nd->left) + count_left_leaves_rec(nd->right);
        }

    public:
        // count nodes that are leaves in a binary tree and that are the left child of their respective parent. The root is not counted.
        int count_left_leaves() const{
            return count_left_leaves_rec(rt);
        }

        //count nodes that are leaves in a binary tree and that are the left child of their respective parent. The root is not counted.
        int count_left_leaves_bfs() const {
            std::vector<Position> nodes;
            breadthfirst(root(), nodes);

            int count = 0;

            for (const Position& pos : nodes) {
                if (pos.is_null() || pos.is_root()) {
                    continue; // Skip null positions and the root
                }

                if (pos.is_external() && pos.parent().left() == pos) {
                    count++;
                }
            }

            return count;
        }
};


template <typename Position, typename Container>
void inorder(Position p, Container& visited) {
    if (!p.is_null()) {
        inorder(p.left(), visited);
        visited.push_back(p);
        inorder(p.right(), visited);
    }
}

template <typename Position, typename Container>
void breadthfirst(Position p, Container& visited) {
    if (!p.is_null()) {
        std::queue<Position> fringe;
        fringe.push(p);
        while (!fringe.empty()) {
            Position curr = fringe.front();
            fringe.pop();
            visited.push_back(curr);
            for (Position c : curr.children())
                fringe.push(c);
        }
    }
}