#include "tree.h"
#include <vector>
#include <unordered_set>
#include <fstream>
#include <cctype>

static int digit_count(const std::string& s) {  // returns s's length
    return s.length();
}

static bool all_digits(const std::string& s) {  // true if token is all digits (0-9)
    for (char c : s) {
        if (!isdigit(c)) return false;
    }
    return true;
}

// root passed by reference so a new node created here is visible to the caller
static void insert(node_t*& root, const std::string& item, int key) {
    if (root == nullptr) {
        root = new node_t;
        root->key = key;
        root->values.push_back(item);
        root->left = nullptr;
        root->right = nullptr;
    } else if (key == root->key) {
        root->values.push_back(item);
    } else if (key < root->key) {
        insert(root->left, item, key);
    } else {
        insert(root->right, item, key);
    }
}

node_t* build_tree(std::istream& in) {
    // pass 1: collect distinct tokens in first-seen order
    std::vector<std::string> items;
    std::unordered_set<std::string> seen;

    std::string token;
    while (in >> token) {
        if (!all_digits(token)) {
            std::cout << "Invalid data: " << token << std::endl;
            continue;
        }
        if (seen.find(token) == seen.end()) {
            seen.insert(token);
            items.push_back(token);
        }
    }

    // pass 2: insert into BST in the order collected
    node_t* root = nullptr;
    for (const std::string& item : items) {
        insert(root, item, digit_count(item));
    }

    return root;
}

static void print_node(node_t* node, int depth, std::ofstream& out) {  // writes one line: indent, key, values
    out << std::string(depth * 2, ' ') << "=" << node->key << ":";
    for (const std::string& v : node->values) {
        out << " " << v;
    }
    out << std::endl;
}

static void walk_preorder(node_t* root, int depth, std::ofstream& out) {  // node, then left, then right
    if (root == nullptr) return;
    print_node(root, depth, out);
    walk_preorder(root->left, depth + 1, out);
    walk_preorder(root->right, depth + 1, out);
}

void print_preorder(node_t* root, const std::string& basename) {
    std::ofstream out(basename + ".preorder");
    walk_preorder(root, 0, out);
}

static void walk_postorder(node_t* root, int depth, std::ofstream& out) {  // left, then right, then node
    if (root == nullptr) return;
    walk_postorder(root->left, depth + 1, out);
    walk_postorder(root->right, depth + 1, out);
    print_node(root, depth, out);
}

void print_postorder(node_t* root, const std::string& basename) {
    std::ofstream out(basename + ".postorder");
    walk_postorder(root, 0, out);
}