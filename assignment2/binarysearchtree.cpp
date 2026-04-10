// BinarySearchTree class implementation file
// Implements all functions declared in binarysearchtree.h
// Uses templates to support any ItemType
// This file is included at the bottom of binarysearchtree.h
// It is part of the template and cannot be compiled separately

#include "binarysearchtree.h"
#include "binarynode.h" 
#include <iostream>
#include <vector>

// Default constructor
template<class ItemType>
BinarySearchTree<ItemType>::BinarySearchTree() {
   rootPtr = nullptr; 
}

// Destructor
template<class ItemType>
BinarySearchTree<ItemType>::~BinarySearchTree() {
    clear(); 
}

// Constructor with root item
template<class ItemType>
BinarySearchTree<ItemType>::BinarySearchTree(const ItemType& rootItem) {
    rootPtr = new BinaryNode<ItemType>(rootItem);
}

// Copy constructor for deep copy
template<class ItemType>
BinarySearchTree<ItemType>::BinarySearchTree(const BinarySearchTree<ItemType>& bst) {
   if (this != &bst) {
        rootPtr = copyTree(bst.rootPtr);  
   }
}

// Recursively copies nodes from another tree
template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::copyTree(BinaryNode<ItemType>* node) const {
    if (!node) return nullptr; 

    BinaryNode<ItemType>* newNode = new BinaryNode<ItemType>(node->getItem());

    newNode->setLeftChildPtr(copyTree(node->getLeftChildPtr()));
    newNode->setRightChildPtr(copyTree(node->getRightChildPtr()));

    return newNode;
}

// Checks if the tree is empty
template<class ItemType>
bool BinarySearchTree<ItemType>::isEmpty() const {
     return rootPtr == nullptr;
}

// Returns the height of the tree
template<class ItemType>
int BinarySearchTree<ItemType>::getHeight() const {
    return getHeightHelper(rootPtr);
}

// Helper function to get height
template <class ItemType>
int BinarySearchTree<ItemType>::getHeightHelper(BinaryNode<ItemType>* node) const {
    if (!node) {
        return 0;
    }
    return 1 + max(getHeightHelper(node->getLeftChildPtr()), getHeightHelper(node->getRightChildPtr()));
}

// Returns the number of nodes in the tree
template<class ItemType>
int BinarySearchTree<ItemType>::getNumberOfNodes() const {
    return countNodes(rootPtr);
}

// Helper function to count nodes
template <class ItemType>
int BinarySearchTree<ItemType>::countNodes(BinaryNode<ItemType>* node) const {
    if (!node) {
        return 0;
    }
    return 1 + countNodes(node->getLeftChildPtr()) + countNodes(node->getRightChildPtr());
}

// Adds a new item to the BST
template<class ItemType>
bool BinarySearchTree<ItemType>::add(const ItemType& item) {
    if (contains(item)) {
        return false; 
    } 
    BinaryNode<ItemType>* newNode = new BinaryNode<ItemType>(item);
    if (!rootPtr) {
        rootPtr = newNode;
        return true;
    }
    return placeNode(rootPtr, newNode) != nullptr;
}

// Deletes all nodes in the tree
template<class ItemType>
void BinarySearchTree<ItemType>::clear() {
    if (!rootPtr) {
        return; 
    }
    clearHelper(rootPtr);
    rootPtr = nullptr;
}

// Helper function to clear the tree recursively
template<class ItemType>
void BinarySearchTree<ItemType>::clearHelper(BinaryNode<ItemType>* node) {
    if (node) {
        clearHelper(node->getLeftChildPtr());
        clearHelper(node->getRightChildPtr());
        delete node;
        node = nullptr; 
    }
}

// Checks if an item exists in the tree
template<class ItemType>
bool BinarySearchTree<ItemType>::contains(const ItemType& item) const {
    return findNode(rootPtr, item) != nullptr;
}

// Inserts a node into the BST in the correct position
template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::placeNode(BinaryNode<ItemType>* subTreePtr, BinaryNode<ItemType>* newNodePtr) {
    if (!subTreePtr) {
        return newNodePtr;
    }
    if (newNodePtr->getItem() < subTreePtr->getItem()) {
        subTreePtr->setLeftChildPtr(placeNode(subTreePtr->getLeftChildPtr(), newNodePtr));
    } 
    else if (newNodePtr->getItem() > subTreePtr->getItem()) {
        subTreePtr->setRightChildPtr(placeNode(subTreePtr->getRightChildPtr(), newNodePtr));
    } 
    else {
        delete newNodePtr; 
        return subTreePtr; 
    }
    return subTreePtr;
}  // end placeNode

// Finds a node in the tree with the given value
template<class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::findNode(BinaryNode<ItemType>* subTreePtr, const ItemType& target) const {
    if (!subTreePtr) {
        return nullptr;
    }
    if (subTreePtr->getItem() == target) {
        return subTreePtr;
    }
    if (target < subTreePtr->getItem()) {
        return findNode(subTreePtr->getLeftChildPtr(), target);
    }
    return findNode(subTreePtr->getRightChildPtr(), target);
}  // end findNode

// Performs an inorder traversal
template<class ItemType>
void BinarySearchTree<ItemType>::inorderTraverse(void visit(ItemType&)) const {
    inorderHelper(rootPtr, visit);
}  // end inorder

template<class ItemType>
void BinarySearchTree<ItemType>::inorderHelper(BinaryNode<ItemType>* node, void visit(ItemType&)) const {
    if (node) {
        inorderHelper(node->getLeftChildPtr(), visit);
        ItemType item = node->getItem();
        visit(item);
        inorderHelper(node->getRightChildPtr(), visit);
    }
}

// Rebalances the tree for minimal height
template<class ItemType>
void BinarySearchTree<ItemType>::rebalance() {
    if (!rootPtr) {
        return; 
    }

    vector<ItemType> sortedItems;

    collectItemsInorder(rootPtr, sortedItems);

    clear(); 

    rootPtr = insertBalancedHelper(sortedItems.data(), 0, sortedItems.size() - 1);
}

// Helper function to insert nodes from a sorted array
template <class ItemType>
BinaryNode<ItemType>* BinarySearchTree<ItemType>::insertBalancedHelper(const ItemType* items, int start, int end) {
    if (start > end) return nullptr;  

    int mid = start + (end - start + 1) / 2;
    BinaryNode<ItemType>* newNode = new BinaryNode<ItemType>(items[mid]);  

    newNode->setLeftChildPtr(insertBalancedHelper(items, start, mid - 1));
    newNode->setRightChildPtr(insertBalancedHelper(items, mid + 1, end));

    return newNode;  
}

// Collects items using inorder traversal
template <class ItemType>
void BinarySearchTree<ItemType>::collectItemsInorder(BinaryNode<ItemType>* node, vector<ItemType>& items) const {
    if (node) {
        collectItemsInorder(node->getLeftChildPtr(), items);
        items.push_back(node->getItem());
        collectItemsInorder(node->getRightChildPtr(), items);
    }
}

// Constructs a tree from a sorted array
template<class ItemType>
bool BinarySearchTree<ItemType>::readTree(ItemType arr[], int n) {
    if (n <= 0) {
        return false; 
    }

    clear();
    
    rootPtr = insertBalancedHelper(arr, 0, n - 1);

    return true;
}

// Displays the tree sideways
template<class ItemType>
void BinarySearchTree<ItemType>::displaySideways() const {
    sideways(rootPtr, 0);
}

// Helper function for recursive sideways display
template<class ItemType>
void BinarySearchTree<ItemType>::sideways(BinaryNode<ItemType>* current, int level) const {
   if (current != nullptr) {
        level++;
        sideways(current->getRightChildPtr(), level);
        for (int i = level; i > 0; i--) {
            cout << "    ";
        }
        cout << current->getItem() << endl;
        sideways(current->getLeftChildPtr(), level);
    }
}

// Operator overload
template<class ItemType>
bool BinarySearchTree<ItemType>::operator==(const BinarySearchTree<ItemType>& other) const {
    return areTreesEqual(rootPtr, other.rootPtr);
}

// Helper function to compare two trees
template<class ItemType>
bool BinarySearchTree<ItemType>::areTreesEqual(BinaryNode<ItemType>* node1, BinaryNode<ItemType>* node2) const {
    if (!node1 && !node2) {
        return true;  
    }
    if (!node1 || !node2) {
        return false; 
    }

    return (node1->getItem() == node2->getItem()) && areTreesEqual(node1->getLeftChildPtr(), node2->getLeftChildPtr()) && areTreesEqual(node1->getRightChildPtr(), node2->getRightChildPtr());
}

// Operator overload
template<class ItemType>
bool BinarySearchTree<ItemType>::operator!=(const BinarySearchTree<ItemType>& other) const {
    return !(*this == other);
}
