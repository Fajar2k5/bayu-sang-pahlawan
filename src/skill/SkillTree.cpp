#include "../../include/skill/SkillTree.hpp"
#include "../../include/config/ConfigExceptions.hpp"

SkillTree::SkillTree() {
    this->root = nullptr;
}

SkillTree::SkillTree(shared_ptr<SkillTreeNode> root) {
    this->root = root;
}

SkillTree::~SkillTree() {}

SkillTree SkillTree::growTreeFromFile(const string& filePath) {
    FileReader reader(filePath);
    SkillTree tree;
    string skillId;
    bool valid = reader.getNextItem(skillId);
    if (!valid) return tree;

    shared_ptr<SkillTreeNode> root = make_shared<SkillTreeNode>(SkillRegistry::getSkill(skillId));
    root->setSelf(root);
    tree.setRoot(root);
    while (reader.getNextLine()) {
        string childId, parentId;
        valid = reader.getNextItem(childId);
        valid &= reader.getNextItem(parentId);
        if (!valid) throw ConfigInvalidException(filePath);
        tree.addChild(childId, parentId);
    }

    return tree;
}

shared_ptr<SkillTreeNode> SkillTree::getRoot() {
    return this->root;
}
void SkillTree::setRoot(shared_ptr<SkillTreeNode> newRoot) {
    this->root = newRoot;
}

vector<Skill*> SkillTree::findLearnable(const vector<Skill*> knownSkills) {
    vector<Skill*> learnableSkills;
    for (Skill* knownSkill : knownSkills) {
        SkillTreeNode* node = this->findNodeWithSkill(knownSkill->getId())->getSelf().get();
        if (node != nullptr) {
            for (shared_ptr<SkillTreeNode> child : node->getChildren()) {
                if (!child->hasSkillList(knownSkills)) learnableSkills.push_back(child->getSkill().get());
            }
        }
    }
    return learnableSkills;
}

bool SkillTree::isForgettable(Skill* skill, const vector<Skill*> knownSkills) {
    SkillTreeNode* node = this->findNodeWithSkill(skill->getId())->getSelf().get();
    for (shared_ptr<SkillTreeNode> child : node->getChildren()) {
        if (!child->hasSkillList(knownSkills)) return false;
    }
    return true;
}

void SkillTree::addChild(const string& childId, const string& parentId) {
    auto childSkill = SkillRegistry::getSkill(childId);
    shared_ptr<SkillTreeNode> child = make_shared<SkillTreeNode>(childSkill);
    child->setSelf(child);
    shared_ptr<SkillTreeNode> parent = this->root->findNodeWithSkill(parentId);
    child->setParent(parent);
    parent->addChild(child);
}

shared_ptr<SkillTreeNode> SkillTree::findNodeWithSkill(const string& skillId) {
    return this->root->findNodeWithSkill(skillId);
}

vector<shared_ptr<Skill>> SkillTree::findChildSkill(const string& skillId) {
    vector<shared_ptr<SkillTreeNode>> childrenNodes = this->root->findNodeWithSkill(skillId)->getChildren();
    vector<shared_ptr<Skill>> childrenSkills;
    for (shared_ptr<SkillTreeNode> childNode : childrenNodes) {
        childrenSkills.push_back(childNode->getSkill());
    }
    return childrenSkills;
}

void SkillTree::display() { this->root->display(); }