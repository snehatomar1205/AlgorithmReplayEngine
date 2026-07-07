#include "algorithms/tree/BinaryTreeTraversal.h"
#include <sstream>

BinaryTreeTraversal::BinaryTreeTraversal(Order o) : order(o) {}

string BinaryTreeTraversal::name() const {
    if (order == Order::Inorder)   return "Inorder Traversal";
    if (order == Order::Preorder)  return "Preorder Traversal";
    return "Postorder Traversal";
}

string BinaryTreeTraversal::key() const {
    if (order == Order::Inorder)  return "inorder";
    if (order == Order::Preorder) return "preorder";
    return "postorder";
}

unique_ptr<Node> BinaryTreeTraversal::buildTree() {
    auto root          = make_unique<Node>(4);
    root->left         = make_unique<Node>(2);
    root->left->left   = make_unique<Node>(1);
    root->left->right  = make_unique<Node>(3);
    root->right        = make_unique<Node>(6);
    root->right->left  = make_unique<Node>(5);
    root->right->right = make_unique<Node>(7);
    return root;
}

Event BinaryTreeTraversal::makeEvent(EventType t, const string& msg, const map<string,string>& info) const {
    Event e;
    e.type = t; e.algoName = name(); e.message = msg; e.data = visited; e.info = info;
    return e;
}

void BinaryTreeTraversal::visit(int val) {
    visited.push_back(val);
    emit(makeEvent(EventType::TreeTraversal, "Visit node " + to_string(val) + " (visit #" + to_string(visited.size()) + ")", {{"node",to_string(val)}}));
}

void BinaryTreeTraversal::run(function<void(const Event&)> emitFn) {
    emit = emitFn; visited.clear();
    auto root = buildTree();
    emit(makeEvent(EventType::TreeTraversal, "Tree: root=4, left subtree {1,2,3}, right subtree {5,6,7}"));
    if      (order == Order::Inorder)   inorder(root.get());
    else if (order == Order::Preorder)  preorder(root.get());
    else                                postorder(root.get());
    emit(makeEvent(EventType::Completion, name() + " done"));
}

void BinaryTreeTraversal::inorder(Node* n)   { if (!n) return; inorder(n->left.get()); visit(n->val); inorder(n->right.get()); }
void BinaryTreeTraversal::preorder(Node* n)  { if (!n) return; visit(n->val); preorder(n->left.get()); preorder(n->right.get()); }
void BinaryTreeTraversal::postorder(Node* n) { if (!n) return; postorder(n->left.get()); postorder(n->right.get()); visit(n->val); }
