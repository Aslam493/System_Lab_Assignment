#include<iostream>
#include "ast.hpp"
using namespace std;
extern int yylineno;
Node* make_IntermediateNode(const string& s,Node *left,Node *right,int Line){
    return new Node(s,left,right,Line);
}
Node* INT_Node(int val,int Line){
    Node *temp=new Node("INTEGER",nullptr,nullptr,Line);
    temp->i_val=val;
    return temp;

}
Node* Cha_Node(const string& s,int Line){
    Node *temp=new Node("IDENTIFIER",nullptr,nullptr,Line);
    temp->s_val=s;
    return temp;
}
Node* String_Node(const string& s,int Line){
    Node *temp=new Node("STRING",nullptr,nullptr,Line);
    temp->s_val=s;
    return temp;

}
void pretty_printing_ast(Node* root, const string& prefix, bool isLast) {
    if (!root) {
        cout << prefix << (isLast ? "└── " : "├── ") << "(null)" << endl;
        return;
    }
    
    // Print current node with connector
    cout << prefix << (isLast ? "└── " : "├── ");
    
    // Print node type and value
    cout << root->type;
    
    if (root->type == "INTEGER") {
        cout << "(" << root->i_val << ")";
    } else if (root->type == "STRING") {
        cout << "(\"" << root->s_val << "\")";
    } else if (root->type == "IDENTIFIER") {
        cout << "(" << root->s_val << ")";
    }
    
    cout << endl;
    
    // Prepare prefix for children
    string childPrefix = prefix + (isLast ? "    " : "│   ");
    
    // Handle binary nodes (both children present)
    if (root->left != nullptr && root->right != nullptr) {
        pretty_printing_ast(root->left, childPrefix, false);  // left is not last
        pretty_printing_ast(root->right, childPrefix, true);   // right is last
    }
    // Handle left-only child
    else if (root->left != nullptr) {
        pretty_printing_ast(root->left, childPrefix, true);
    }
    // Handle right-only child
    else if (root->right != nullptr) {
        pretty_printing_ast(root->right, childPrefix, true);
    }
}
void printtree(Node* root){
    if(!root)
    return;
     string s="";
    s="<--"+root->type;
    if(root->type=="INTEGER"){
        s=s+"("+to_string(root->i_val)+")";
    }
    else if(root->type=="STRING"){
        s=s+"("+(root->s_val)+")";
    }
    else if(root->type=="IDENTIFIER"){
        s=s+"("+(root->s_val)+")";
    }
   
        s=s+"-->";
    
    if(root->left!=nullptr){
       string ans="";
        ans=ans+root->left->type;
        if(root->left->type=="INTEGER"){
        ans=ans+"("+to_string(root->left->i_val)+")";
       }
       if(root->left->type=="STRING"){
        ans=ans+"("+(root->left->s_val)+")";
    }
    if(root->left->type=="IDENTIFIER"){
      ans=ans+"("+(root->left->s_val)+")";
    }
    s=ans+s;
    }
    else{
      s="(.)"+s;
    }
    if(root->right!=nullptr){
        string ans="";
        ans=ans+root->right->type;
        if(root->right->type=="INTEGER"){
          ans=ans+"("+to_string(root->right->i_val)+")";
        }
        else if(root->right->type=="STRING"){
            ans=ans+"("+(root->right->s_val)+")";
        }
        else if(root->right->type=="IDENTIFIER"){
            ans=ans+"("+(root->right->s_val)+")";
        }
       s=s+ans;
    }
    else{
        s=s+"(.)";
    }
    cout<<s<<endl;
    printtree(root->left);
    printtree(root->right);
}
