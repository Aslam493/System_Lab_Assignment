#ifndef AST_HPP
#define AST_HPP
#include<iostream>
#include<string>
using namespace std;
class Node{
    public:
    string type;
    string s_val;
    int i_val;
    Node *left;
    Node *right;
    int Line;
    Node(string s,Node *l=nullptr,Node *r=nullptr,int L=0)
    : type(s),
    s_val(""),
    left(l),
    right(r) ,i_val(0) ,Line(L) {}
};
Node* make_IntermediateNode(const string &s,Node* l,Node* r,int Line);
Node* INT_Node(int val,int Line);
Node* Cha_Node(const string &s,int Line);
Node* String_Node(const string &s,int Line);
void printtree(Node* root);
void pretty_printing_ast(Node* root, const string& prefix = "", bool isLast = true);
#endif