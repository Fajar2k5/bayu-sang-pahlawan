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

shared_ptr<SkillTreeNode> SkillTreeNode::findNodeWithSkill(const string& skillId) {
    if (this->skill->getId() == skillId) return this->self;
    for (shared_ptr<SkillTreeNode> child : this->children) {
        shared_ptr<SkillTreeNode> node = child->findNodeWithSkill(skillId);
        if (node != nullptr) return node;
    }
    return nullptr;
}

void SkillTreeNode::display() {
    cout << this->skill->getId() << endl;
    for (shared_ptr<SkillTreeNode> child : this->children) {
        child->display();
    }
}