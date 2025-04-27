#include "../../include/skill/SkillTree.hpp"

SkillTree::SkillTree() {
    this->root = nullptr;
}

SkillTree::SkillTree(SkillTreeNode* root) {
    this->root = root;
}

SkillTree::~SkillTree() { }

SkillTreeNode* SkillTree::getRoot() const {
    return this->root;
}
void SkillTree::setRoot(SkillTreeNode* newRoot) {
    this->root = newRoot;
}

vector<Skill> SkillTree::findChildSkill(const Skill& skill) {
    vector<SkillTreeNode*> childrenNodes = this->root->findNodeWithSkill(skill)->getChildren();
    vector<Skill> childrenSkills;
    for (SkillTreeNode* childNode : childrenNodes) {
        childrenSkills.push_back(*(childNode->getSkill()));
    }
    return childrenSkills;
}