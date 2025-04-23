#ifndef __SKILLTREENODE__HPP__
#define __SKILLTREENODE__HPP__

#include "Skill.hpp"

class SkillTreeNode {
private:
    Skill* skill;
    SkillTreeNode* parent;
    vector<SkillTreeNode*> children;

public:
    SkillTreeNode();
    SkillTreeNode(Skill* skill, SkillTreeNode* parent);
    ~SkillTreeNode();

    Skill* getSkill() const;
    SkillTreeNode* getParent() const;
    vector<SkillTreeNode*> getChildren() const;

    SkillTreeNode* findNodeWithSkill(const Skill& skill);
};

#endif