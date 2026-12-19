#include<iostream>
using namespace std;
template <class t>
class BNode {
public:
    t data;
    BNode<t>* left, * right;
    BNode(t d)
    {
        data = d;
        left = right = NULL;
    }
};

template <class t>
class BST
{
    BNode<t>* root;
public:
    BST()
    {
        root = NULL;
    }

    void insert(t val)
    {
        BNode<t>* temp = new BNode<t>(val);
        if (root == NULL)
            root = temp;
        else
        {
            BNode<t>* pcurr = NULL;
            BNode<t>* curr = root;
            while (curr != NULL)
            {
                pcurr = curr;
                if (val < curr->data)
                    curr = curr->left;
                else
                    curr = curr->right;
            }
            if (val < pcurr->data)
                pcurr->left = temp;
            else
                pcurr->right = temp;

        }
    }
    BNode<t>* search_rec(BNode<t>* curr, t target)
    {
        if (curr == NULL || curr->data == target)
            return curr;
        else
        {
            if (target < curr->data)
                curr = curr->left;
            else
                curr = curr->right;

            return search_rec(curr, target);
        }
    }
    int count_rec(BNode<t>* curr)
    {
        if (curr == NULL)
            return 0;
        else if (curr->left == NULL && curr->right == NULL)
            return 1;
        else
            return count_rec(curr->left) + count_rec(curr->right);

    }
    void inorder(BNode<t>* curr)
    {
        if (curr != NULL)
        {
            inorder(curr->left);
            cout << curr->data << "  ";
            inorder(curr->right);
        }
    }

    int preorder_count(BNode<t>* curr, int count)
    {
        if (curr != NULL)
        {
            if (curr->left == NULL && curr->right == NULL)
                count++;
            count = preorder_count(curr->left, count);
            return preorder_count(curr->right, count);

        }
        return count;
    }

    BNode<t>* getRoot()
    {
        return root;
    }

};
/*
int main()
{
    BST<int> tree;

    tree.insert(10);
    tree.insert(20);
    tree.insert(5);
    //tree.insert(2);
    tree.insert(15);
    tree.insert(25);

    tree.inorder(tree.getRoot());
    cout<<endl;
    BNode<int> * curr=tree.search_rec(tree.getRoot(),195);
    if(curr)
        cout<<curr->data<<endl;
    else
        cout<<"Not Found";


    cout<<endl;
    cout<<"Count: "<<tree.count_rec(tree.getRoot())<<endl;
    int count=0;
    count=tree.preorder_count(tree.getRoot(),count);
    cout<<"Count: "<<count<<endl;
    return 0;
}*/
