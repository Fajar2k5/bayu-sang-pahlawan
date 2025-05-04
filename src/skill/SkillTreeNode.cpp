#include "../../include/skill/SkillTreeNode.hpp"

SkillTreeNode::SkillTreeNode() {}

SkillTreeNode::SkillTreeNode(shared_ptr<Skill> skill) {
    this->skill = skill;
}

SkillTreeNode::~SkillTreeNode() {}

shared_ptr<Skill> SkillTreeNode::getSkill() const { return this->skill; }
shared_ptr<SkillTreeNode> SkillTreeNode::getSelf() const { return this->self; }
void SkillTreeNode::setSelf(shared_ptr<SkillTreeNode> self) { this->self = self; }
shared_ptr<SkillTreeNode> SkillTreeNode::getParent() const { return this->parent; }
void SkillTreeNode::setParent(shared_ptr<SkillTreeNode> parent) { this->parent = parent; }
vector<shared_ptr<SkillTreeNode>> SkillTreeNode::getChildren() const { return this->children; }
void SkillTreeNode::addChild(shared_ptr<SkillTreeNode> child) { this->children.push_back(child); }

bool SkillTreeNode::hasSkillList(const vector<Skill*>& skillList) {
    for (Skill* skill : skillList) {
        if (this->skill->getId() == skill->getId()) return true;
    }
    for (shared_ptr<SkillTreeNode> child : this->children) {
        if (child->hasSkillList(skillList)) return true;
    }
    return false;
}
shared_ptr<SkillTreeNode> SkillTreeNode::findNodeWithSkill(const string& skillId) {
    if (this->skill->getId() == skillId) return this->self;
    for (shared_ptr<SkillTreeNode> child : this->children) {
        shared_ptr<SkillTreeNode> node = child->findNodeWithSkill(skillId);
        if (node != nullptr) return node;
    }
    return nullptr;
}

int SkillTreeNode::display(int depth, int line, int maxLength, int space, string prefix) {
    int size = children.size();
    int nextMaxLength = 0;
    for (int i = 0; i < size; i++) {
        int currentLength = children[i]->skill->getId().length();
        if (nextMaxLength < currentLength) nextMaxLength = currentLength;
    }
    if (maxLength == 0) {
        maxLength = skill->getId().length();
    }
    space += maxLength;

    line += size / 2;
    
    // Print left half of the children
    for (int i = 0; i < size / 2; i++) {
        line += children[i]->display(depth + 1, line - i, nextMaxLength, space, string(space + 3 * depth, ' ') + " ┌─");
    }

    // Print current node
    if (size % 2 == 0) {
        cout << prefix << padCenter(skill->getId(), maxLength);
        if (size > 0) cout << "─┤";
        cout << endl;
    } else {
        children[size / 2]->display(depth + 1, line, nextMaxLength, space, prefix + padCenter(skill->getId(), maxLength) + "───");
    }

    // Print right half of the children
    for (int i = (size + 1) / 2; i < size; i++) {
        children[i]->display(depth + 1, line + i, nextMaxLength, space, string(space + 3 * depth, ' ') + " └─");
    }

    return size;
}

string SkillTreeNode::padCenter(const string& str, int totalWidth) {
    if (totalWidth <= str.size()) return str;

    int totalPadding = totalWidth - str.size();
    int leftPadding = totalPadding / 2;
    int rightPadding = totalPadding - leftPadding;

    return string(leftPadding, ' ') + str + string(rightPadding, ' ');
}