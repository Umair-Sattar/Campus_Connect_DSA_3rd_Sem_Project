#ifndef STUDENT_BST_H
#define STUDENT_BST_H

#include"../Classes/Student.h"

class StudentBSTNode
{
private:
    Student* data;
    StudentBSTNode* left;
    StudentBSTNode* right;

public:
    StudentBSTNode(Student* data);

    Student* getData() const;
    StudentBSTNode* getLeft() const;
    StudentBSTNode* getRight() const;
    void setData(Student* data);
    void setLeft(StudentBSTNode* left);
    void setRight(StudentBSTNode* right);
};

class StudentBST
{
private:
    StudentBSTNode* root;
    int size;

    StudentBSTNode* insertNode(StudentBSTNode* node, Student* student,
        bool& inserted);
    Student* searchNode(StudentBSTNode* node, int studentId) const;
    StudentBSTNode* deleteNode(StudentBSTNode* node, int studentId,
        bool& deleted);
    StudentBSTNode* findMinimum(StudentBSTNode* node) const;
    void displayInOrderNode(StudentBSTNode* node) const;
    void clearNode(StudentBSTNode* node);

public:
    StudentBST();
    ~StudentBST();

    StudentBST(const StudentBST&) = delete;
    StudentBST& operator=(const StudentBST&) = delete;

    bool insert(Student* student);
    Student* searchById(int studentId) const;
    bool deleteById(int studentId);
    bool isEmpty() const;
    int getSize() const;
    StudentBSTNode* getRoot() const;
    void displayInOrder() const;
    void clear();
};

// Function definitions
#include<iostream>
#include<iomanip>

using namespace std;

StudentBSTNode::StudentBSTNode(Student* data)
{
    this->data = data;
    left = nullptr;
    right = nullptr;
}

Student* StudentBSTNode::getData() const
{
    return data;
}

StudentBSTNode* StudentBSTNode::getLeft() const
{
    return left;
}

StudentBSTNode* StudentBSTNode::getRight() const
{
    return right;
}

void StudentBSTNode::setData(Student* data)
{
    this->data = data;
}

void StudentBSTNode::setLeft(StudentBSTNode* left)
{
    this->left = left;
}

void StudentBSTNode::setRight(StudentBSTNode* right)
{
    this->right = right;
}

StudentBST::StudentBST()
{
    root = nullptr;
    size = 0;
}

StudentBST::~StudentBST()
{
    clear();
}

StudentBSTNode* StudentBST::insertNode(StudentBSTNode* node,
    Student* student, bool& inserted)
{
    if (node == nullptr)
    {
        inserted = true;
        return new StudentBSTNode(student);
    }

    if (student->getStudentId() < node->getData()->getStudentId())
    {
        node->setLeft(insertNode(node->getLeft(), student, inserted));
    }
    else if (student->getStudentId() > node->getData()->getStudentId())
    {
        node->setRight(insertNode(node->getRight(), student, inserted));
    }

    return node;
}

bool StudentBST::insert(Student* student)
{
    if (student == nullptr)
    {
        return false;
    }

    bool inserted = false;
    root = insertNode(root, student, inserted);

    if (inserted)
    {
        size++;
    }

    return inserted;
}

Student* StudentBST::searchNode(StudentBSTNode* node, int studentId) const
{
    if (node == nullptr)
    {
        return nullptr;
    }

    if (studentId == node->getData()->getStudentId())
    {
        return node->getData();
    }

    if (studentId < node->getData()->getStudentId())
    {
        return searchNode(node->getLeft(), studentId);
    }

    return searchNode(node->getRight(), studentId);
}

Student* StudentBST::searchById(int studentId) const
{
    return searchNode(root, studentId);
}

StudentBSTNode* StudentBST::findMinimum(StudentBSTNode* node) const
{
    if (node == nullptr || node->getLeft() == nullptr)
    {
        return node;
    }

    return findMinimum(node->getLeft());
}

StudentBSTNode* StudentBST::deleteNode(StudentBSTNode* node,
    int studentId, bool& deleted)
{
    if (node == nullptr)
    {
        return nullptr;
    }

    if (studentId < node->getData()->getStudentId())
    {
        node->setLeft(deleteNode(node->getLeft(), studentId, deleted));
    }
    else if (studentId > node->getData()->getStudentId())
    {
        node->setRight(deleteNode(node->getRight(), studentId, deleted));
    }
    else
    {
        deleted = true;

        if (node->getLeft() == nullptr)
        {
            StudentBSTNode* rightNode = node->getRight();
            delete node;
            return rightNode;
        }

        if (node->getRight() == nullptr)
        {
            StudentBSTNode* leftNode = node->getLeft();
            delete node;
            return leftNode;
        }

        StudentBSTNode* successor = findMinimum(node->getRight());
        node->setData(successor->getData());
        bool successorDeleted = false;
        node->setRight(deleteNode(node->getRight(),
            successor->getData()->getStudentId(), successorDeleted));
    }

    return node;
}

bool StudentBST::deleteById(int studentId)
{
    bool deleted = false;
    root = deleteNode(root, studentId, deleted);

    if (deleted)
    {
        size--;
    }

    return deleted;
}

bool StudentBST::isEmpty() const
{
    return root == nullptr;
}

int StudentBST::getSize() const
{
    return size;
}

StudentBSTNode* StudentBST::getRoot() const
{
    return root;
}

void StudentBST::displayInOrderNode(StudentBSTNode* node) const
{
    if (node == nullptr)
    {
        return;
    }

    displayInOrderNode(node->getLeft());

    Student* student = node->getData();
    cout << left << '|' << setw(8) << student->getStudentId()
        << '|' << setw(18) << student->getRegistrationNo()
        << '|' << setw(24) << student->getFullName()
        << '|' << setw(12) << student->getDepartmentId()
        << '|' << setw(10) << student->getSemester()
        << '|' << setw(28) << student->getEmail()
        << '|' << setw(16) << student->getPhone()
        << '|' << setw(10) << (student->getIsActive() ? "Yes" : "No")
        << '|' << endl;

    displayInOrderNode(node->getRight());
}

void StudentBST::displayInOrder() const
{
    if (isEmpty())
    {
        cout << "Student BST is empty." << endl;
        return;
    }

    cout << '+' << setfill('-') << setw(133) << "" << '+'
        << setfill(' ') << endl;
    cout << left << '|' << setw(8) << " ID"
        << '|' << setw(18) << " Registration"
        << '|' << setw(24) << " Full Name"
        << '|' << setw(12) << " Department"
        << '|' << setw(10) << " Semester"
        << '|' << setw(28) << " Email"
        << '|' << setw(16) << " Phone"
        << '|' << setw(10) << " Active" << '|' << endl;
    cout << '+' << setfill('-') << setw(133) << "" << '+'
        << setfill(' ') << endl;

    displayInOrderNode(root);
    cout << '+' << setfill('-') << setw(133) << "" << '+'
        << setfill(' ') << endl;
}

void StudentBST::clearNode(StudentBSTNode* node)
{
    if (node == nullptr)
    {
        return;
    }

    clearNode(node->getLeft());
    clearNode(node->getRight());
    delete node;
}

void StudentBST::clear()
{
    clearNode(root);
    root = nullptr;
    size = 0;
}

#endif
