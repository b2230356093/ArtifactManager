#include "RedBlackTree.h"

RedBlackTree::RedBlackTree()
    : root(nullptr)
{
}

RedBlackTree::~RedBlackTree()
{
    clear();
}

void RedBlackTree::clear()
{
    clear(root);
    root = nullptr;
}

void RedBlackTree::clear(ResearcherNode *node){
    if (node){
        clear(node->left);
        clear(node->right);
        delete node;}}

ResearcherNode *RedBlackTree::findResearcher(const std::string &fullName) const
{
    return find(root, fullName);
}

ResearcherNode *RedBlackTree::find(ResearcherNode *node, const std::string &fullName) const
{
    if(!node || node->data.fullName ==fullName) return node;
    if(fullName <node->data.fullName) return find(node->left, fullName);
    return find(node->right, fullName);
}

bool RedBlackTree::insertResearcher(const Researcher &researcher)
{
    if (findResearcher(researcher.fullName) != nullptr) {
        return false;}

    bool inserted = false;
    ResearcherNode *new_node = new ResearcherNode(researcher);
    new_node->color = RED;
    new_node->left =nullptr;
    new_node->right = nullptr;
    new_node->parent =nullptr;

    root = bstInsert(root, new_node, inserted);
    if (inserted) insertFixup(new_node);
    else{delete new_node;}
    return inserted;
}

ResearcherNode *RedBlackTree::bstInsert(ResearcherNode *current, ResearcherNode *node, bool &inserted)
{
    if(!current){
        inserted = true;
        return node;}
    if (node->data.fullName <current->data.fullName) {
        current->left =bstInsert(current->left,node,inserted);
        current->left->parent =current;}
    else if (node->data.fullName >current->data.fullName) {
        current->right =bstInsert(current->right,node,inserted);
        current->right->parent =current;}
    else {inserted = false;}
    return current;
}

void RedBlackTree::insertFixup(ResearcherNode *node)
{
    while(node !=root &&node->parent->color == RED) {
        if(node->parent==node->parent->parent->left) {
            ResearcherNode *uncle =node->parent->parent->right;
            if(uncle && uncle->color== RED) {
                node->parent->color =BLACK;
                uncle->color= BLACK;
                node->parent->parent->color =RED;
                node= node->parent->parent;}
            else{
                if(node == node->parent->right){
                    node = node->parent;
                    rotateLeft(node);}
                node->parent->color= BLACK;
                node->parent->parent->color =RED;
                rotateRight(node->parent->parent);}}
        else{
            ResearcherNode *uncle = node->parent->parent->left;
            if(uncle &&uncle->color == RED) {
                node->parent->color = BLACK;
                uncle->color=BLACK;
                node->parent->parent->color =RED;
                node =node->parent->parent;}
            else{
                if(node ==node->parent->left){
                    node =node->parent;
                    rotateRight(node);}
                node->parent->color =BLACK;
                node->parent->parent->color=RED;
                rotateLeft(node->parent->parent);
            }}
    }
    root->color= BLACK;
}

bool RedBlackTree::removeResearcher(const std::string &fullName)
{
    ResearcherNode *z = findResearcher(fullName);
    if (z == nullptr) return false;

    ResearcherNode *y = z;
    ResearcherNode *x;
    ResearcherNode *x_parent;
    Color y_original_color = y->color;
    if (z->left == nullptr) {
        x = z->right;
        x_parent = z->parent;
        if (z->parent == nullptr) root = x;
        else if (z == z->parent->left) z->parent->left = x;
        else z->parent->right = x;
        if (x) x->parent = z->parent;
    } else if (z->right == nullptr) {
        x = z->left;
        x_parent = z->parent;
        if (z->parent == nullptr) root = x;
        else if (z == z->parent->left) z->parent->left = x;
        else z->parent->right = x;
        if (x) x->parent = z->parent;
    } else {
        y = minimum(z->right);
        y_original_color = y->color;
        x = y->right;

        if(y->parent == z){
            if (x) x_parent = y;
            else x_parent =y;}
        else{
            x_parent= y->parent;
            if (y->parent->left ==y) y->parent->left = x;
            else y->parent->right = x;
            if(x) x->parent = y->parent;
            y->right = z->right;
            y->right->parent = y;}

        if(z->parent ==nullptr) root =y;
        else if(z ==z->parent->left) z->parent->left = y;
        else z->parent->right = y;
        y->parent =z->parent;

        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    delete z;
    if(y_original_color==BLACK){
        deleteFixup(x, x_parent);}

    return true;
}

void RedBlackTree::deleteFixup(ResearcherNode *node, ResearcherNode *parent) {
    while (node !=root && (node == nullptr || node->color == BLACK)) {
        if (node==parent->left) {
            ResearcherNode *temp = parent->right;
            if (temp && temp->color== RED) {
                temp->color =BLACK;
                parent->color = RED;
                rotateLeft(parent);
                temp = parent->right;}

            if (temp && (temp->left == nullptr || temp->left->color == BLACK) &&
                (temp->right == nullptr || temp->right->color == BLACK)) {
                temp->color = RED;
                node = parent;
                parent = (node != nullptr) ? node->parent : nullptr;}
            else if(temp){
                if(temp->right == nullptr || temp->right->color == BLACK){
                    if(temp->left) temp->left->color = BLACK;
                    temp->color = RED;
                    rotateRight(temp);
                    temp =parent->right;}

                temp->color= parent->color;
                parent->color = BLACK;
                if (temp->right) temp->right->color = BLACK;
                rotateLeft(parent);
                node = root;}
            else{
                node = parent;
                parent = (node != nullptr) ? node->parent : nullptr;}}
        else{
            ResearcherNode *temp = parent->left;

            if (temp && temp->color == RED) {
                temp->color =BLACK;
                parent->color =RED;
                rotateRight(parent);
                temp =parent->left;
            }

            if (temp && (temp->right== nullptr || temp->right->color == BLACK) &&
                (temp->left == nullptr|| temp->left->color == BLACK)){
                temp->color =RED;
                node =parent;
                parent= (node!= nullptr) ?node->parent :nullptr;}
            else if (temp){
                if (temp->left== nullptr ||temp->left->color == BLACK){
                    if (temp->right) temp->right->color =BLACK;
                    temp->color =RED;
                    rotateLeft(temp);
                    temp =parent->left;
                }
                temp->color =parent->color;
                parent->color =BLACK;
                if (temp->left) temp->left->color = BLACK;
                rotateRight(parent);
                node =root;}
            else{
                node = parent;
                parent = (node != nullptr) ? node->parent : nullptr;
            }
        }}

    if (node) node->color = BLACK;
}

ResearcherNode *RedBlackTree::minimum(ResearcherNode *node) const
{
    while (node && node->left!=nullptr) {
        node = node->left;
    }
    return node;
}

void RedBlackTree::rotateLeft(ResearcherNode *x){
    ResearcherNode *y = x->right;
    x->right= y->left;
    if(y->left) y->left->parent =x;
    y->parent = x->parent;
    if(!x->parent) root =y;
    else if(x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left =x;
    x->parent = y;
}

void RedBlackTree::rotateRight(ResearcherNode *y)
{
    ResearcherNode *x = y->left;
    y->left =x->right;
    if (x->right) x->right->parent =y;
    x->parent= y->parent;
    if (!y->parent) root =x;
    else if (y == y->parent->left) y->parent->left = x;
    else y->parent->right =x;
    x->right =y;
    y->parent= x;
}

int RedBlackTree::getResearcherCount() const
{
    return getResearcherCount(root);
}

int RedBlackTree::getResearcherCount(ResearcherNode *node) const
{
    if (node == nullptr) return 0;
    return 1 + getResearcherCount(node->left) + getResearcherCount(node->right);
}

int RedBlackTree::getTotalLoad() const
{
    return getTotalLoad(root);
}

int RedBlackTree::getTotalLoad(ResearcherNode *node) const
{
    if (node == nullptr) return 0;
    return node->data.numAssigned + getTotalLoad(node->left) + getTotalLoad(node->right);
}

void RedBlackTree::traversePreOrderForStats() const
{
    traversePreOrderForStats(root);
}

void RedBlackTree::traversePreOrderForStats(ResearcherNode *node) const
{
    if (!node) return;
    std::cout << node->data.fullName << std::endl;
    traversePreOrderForStats(node->left);
    traversePreOrderForStats(node->right);
}
