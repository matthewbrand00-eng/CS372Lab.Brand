
#include <iostream>
#include <list>
#include <queue>
#include "Tree.h"

// CS 372 Final Exam - Programming Question 1
// Uses the level-order traversal approach from TreeAlgorithms.h.

// Find the fringe (leaf nodes) of a tree in level order.
// The caller is responsible for deleting the returned list.
template <typename T>
std::list<T>& fringe(const Tree<T>& tree)
{
    auto* leaves = new std::list<T>;

    if (tree.isEmpty())
        return *leaves;

    std::queue<Tree<T>> nodes;
    nodes.push(tree);

    while (!nodes.empty())
    {
        Tree<T> current = std::move(nodes.front());
        nodes.pop();

        if (current.isLeaf())
        {
            leaves->push_back(current.root());
        }
        else
        {
            Tree<T> left = current.left();
            Tree<T> right = current.right();

            if (!left.isEmpty())
                nodes.push(std::move(left));

            if (!right.isEmpty())
                nodes.push(std::move(right));
        }
    }

    return *leaves;
}

// Compare the fringes of two trees.
template <typename T>
bool hasSameFringe(const Tree<T>& a, const Tree<T>& b)
{
    std::list<T>& first = fringe(a);
    std::list<T>& second = fringe(b);

    bool same = (first == second);

    delete &first;
    delete &second;

    return same;
}

int main()
{
    // Tree A: root 10, with leaves 5 and 15.
    Tree<int> treeA(
        Tree<int>({}, 5, {}),
        10,
        Tree<int>({}, 15, {})
    );

    // Tree B: different shape, but the same leaves.
    Tree<int> treeB(
        Tree<int>(
            Tree<int>({}, 5, {}),
            10,
            Tree<int>({}, 15, {})
        ),
        20,
        Tree<int>()
    );

    std::cout << "Tree A fringe: ";
    std::list<int>& leavesA = fringe(treeA);

    for (int value : leavesA)
        std::cout << value << " ";

    std::cout << "\nTree B fringe: ";
    std::list<int>& leavesB = fringe(treeB);

    for (int value : leavesB)
        std::cout << value << " ";

    std::cout << "\nSame fringe? "
              << (hasSameFringe(treeA, treeB) ? "Yes" : "No")
              << '\n';

    delete &leavesA;
    delete &leavesB;

    return 0;
}
