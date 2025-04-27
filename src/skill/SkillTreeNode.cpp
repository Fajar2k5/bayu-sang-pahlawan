#include "../../include/skill/SkillTreeNode.hpp"

SkillTreeNode::SkillTreeNode() {}

SkillTreeNode::SkillTreeNode(Skill* skill, SkillTreeNode* parent) {
    this->skill = skill;
    this->parent = parent;
    parent->children.push_back(this);
}

SkillTreeNode::~SkillTreeNode() {}

Skill* SkillTreeNode::getSkill() const { return this->skill; }
SkillTreeNode* SkillTreeNode::getParent() const { return this->parent; }
vector<SkillTreeNode*> SkillTreeNode::getChildren() const { return this->children; }

SkillTreeNode* SkillTreeNode::findNodeWithSkill(const Skill& skill) {
    if (this->skill == &skill) return this;
    for (SkillTreeNode* child : this->children) {
        SkillTreeNode* node = child->findNodeWithSkill(skill);
        if (node != nullptr) return node;
    }
    return nullptr;
}