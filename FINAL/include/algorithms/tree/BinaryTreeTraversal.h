#pragma once
#include <memory>
#include <vector>
#include <string>
#include <map>
#include <functional>
#include "core/IAlgorithm.h"

using namespace std;

struct Node {
    int val;
    unique_ptr<Node> left, right;
    Node(int v) : val(v) {}
};

class BinaryTreeTraversal : public IAlgorithm {
public:
    enum class Order { Inorder, Preorder, Postorder };
    BinaryTreeTraversal(Order order);
    void   run(function<void(const Event&)> emitFn) override;
    string name() const override;
    string key()  const override;
private:
    Order                        order;
    vector<int>                  visited;
    function<void(const Event&)> emit;
    unique_ptr<Node> buildTree();
    void inorder  (Node* n);
    void preorder (Node* n);
    void postorder(Node* n);
    void visit(int val);
    Event makeEvent(EventType t, const string& msg, const map<string,string>& info = {}) const;
};
