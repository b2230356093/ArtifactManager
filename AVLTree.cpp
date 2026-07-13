#include "AVLTree.h"

AVLTree::AVLTree()
    : root(nullptr)
{
}

AVLTree::~AVLTree()
{
    clear();
}

void AVLTree::clear()
{
    clear(root);
    root = nullptr;
}

void AVLTree::clear(ArtifactNode *node){
    if (node){
    clear(node->left);
    clear(node->right);
    delete node;}
}

int AVLTree::height(ArtifactNode *node) const
{
    return node ? node->height : -1;
}

int AVLTree::getBalance(ArtifactNode *node) const
{
    if (!node) return 0;
    return height(node->left) - height(node->right);
}

ArtifactNode *AVLTree::rotateLeft(ArtifactNode *x)
{
    ArtifactNode *y=x->right;
    ArtifactNode *subtree= y->left;
    y->left =x;
    x->right = subtree;
    x->height =std::max(height(x->left),height(x->right)) + 1;
    y->height =std::max(height(y->left), height(y->right)) + 1;
    return y;
}

ArtifactNode *AVLTree::rotateRight(ArtifactNode *y)
{
    ArtifactNode *x = y->left;
    ArtifactNode *subtree = x->right;
    x->right=y;
    y->left=subtree;
    y->height =std::max(height(y->left), height(y->right)) + 1;
    x->height =std::max(height(x->left), height(x->right)) + 1;
    return x;
}

ArtifactNode *AVLTree::findMinNode(ArtifactNode *node) const
{
    ArtifactNode *current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

ArtifactNode *AVLTree::insert(ArtifactNode *node, const Artifact &artifact, bool &inserted)
{
    if (!node) {
        inserted = true;
        return new ArtifactNode(artifact);}

    if (artifact.artifactID < node->data.artifactID)
        node->left = insert(node->left, artifact, inserted);
    else if (artifact.artifactID > node->data.artifactID)
        node->right = insert(node->right, artifact, inserted);
    else {
        inserted = false;
        return node;}

    node->height = 1 + std::max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if(balance> 1 &&artifact.artifactID<node->left->data.artifactID)
        return rotateRight(node);
    if(balance< -1 && artifact.artifactID> node->right->data.artifactID)
        return rotateLeft(node);
    if(balance >1&& artifact.artifactID >node->left->data.artifactID){
        node->left = rotateLeft(node->left);
        return rotateRight(node);}

    if(balance< -1 &&artifact.artifactID <node->right->data.artifactID){
        node->right =rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

ArtifactNode *AVLTree::remove(ArtifactNode *node, int artifactID, bool &removed)
{
    if(node ==nullptr) return nullptr;

    if(artifactID <node->data.artifactID){
        node->left = remove(node->left, artifactID, removed);}
    else if (artifactID > node->data.artifactID) {
        node->right = remove(node->right, artifactID, removed);}
    else{
        removed = true;
        if(node->left == nullptr || node->right == nullptr) {
            ArtifactNode *temp = node->left ? node->left : node->right;
            if(temp == nullptr){
                temp = node;
                node = nullptr;}
            else{
                *node = *temp;}
            delete temp;}
        else{
            ArtifactNode *temp =findMinNode(node->right);
            node->data= temp->data;
            node->right=remove(node->right, temp->data.artifactID, removed);
        }
    }
    if(node == nullptr) return node;

    node->height = 1+ std::max(height(node->left), height(node->right));
    int balance =getBalance(node);

    if(balance>1 &&getBalance(node->left) >= 0) return rotateRight(node);
    if(balance>1&& getBalance(node->left) <0){
        node->left = rotateLeft(node->left);
        return rotateRight(node);}

    if (balance <-1 && getBalance(node->right) <=0) return rotateLeft(node);
    if (balance< -1&&getBalance(node->right)> 0) {
        node->right =rotateRight(node->right);
        return rotateLeft(node);}

    return node;}

bool AVLTree::insertArtifact(const Artifact &artifact)
{
    bool inserted = false;//tracks whether operation is succesful
    root = insert(root, artifact, inserted);
    return inserted;
}

bool AVLTree::removeArtifact(int artifactID)
{
    bool removed = false;//tracks whether operation is succesful
    root = remove(root, artifactID, removed);
    return removed;
}

ArtifactNode *AVLTree::findArtifact(int artifactID) const
{
    return find(root, artifactID);
}

ArtifactNode *AVLTree::find(ArtifactNode *node, int artifactID) const
{
    if (!node|| node->data.artifactID ==artifactID) return node;
    if (artifactID< node->data.artifactID) return find(node->left,artifactID);
    return find(node->right,artifactID);
}

void AVLTree::setAssignedTo(int artifactID, const std::string &researcherName)
{
    ArtifactNode *node = findArtifact(artifactID);
    if(node != nullptr){
        node->data.assignedToName =researcherName;
        node->data.researchValue+=node->data.rarityLevel;}}


void AVLTree::clearAssignedTo(int artifactID)
{
    ArtifactNode *node = findArtifact(artifactID);
    if(node != nullptr){
        node->data.assignedToName = "";}}

void AVLTree::printUnassigned() const
{
    printUnassigned(root);}

void AVLTree::printUnassigned(ArtifactNode *node) const
{
    if(!node) return;
    printUnassigned(node->left);
    if(node->data.assignedToName == ""){
        std::cout << node->data.artifactID << " " << node->data.name << " "
                  << node->data.rarityLevel << " " << node->data.researchValue << std::endl;}

    printUnassigned(node->right);
}

int AVLTree::getArtifactCount() const
{
    return getArtifactCount(root);
}

int AVLTree::getArtifactCount(ArtifactNode *node) const
{
    if (node == nullptr) return 0;
    return 1 + getArtifactCount(node->left) + getArtifactCount(node->right);
}

int AVLTree::getTotalRarity() const
{
    return getTotalRarity(root);
}

int AVLTree::getTotalRarity(ArtifactNode *node) const
{
    if (node == nullptr) return 0;
    return node->data.rarityLevel + getTotalRarity(node->left) + getTotalRarity(node->right);
}

void AVLTree::traversePostOrderForStats() const
{
    traversePostOrderForStats(root);
}

void AVLTree::traversePostOrderForStats(ArtifactNode *node) const
{
    if (node == nullptr) return;
    traversePostOrderForStats(node->left);
    traversePostOrderForStats(node->right);
    std::cout<< node->data.artifactID<< " " <<node->data.name<<" "
              << node->data.rarityLevel<< " "<< node->data.researchValue <<std::endl;}
