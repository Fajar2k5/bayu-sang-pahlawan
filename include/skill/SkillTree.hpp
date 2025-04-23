#ifndef __SKILLTREE__HPP__
#define __SKILLTREE__HPP__

#include "SkillTreeNode.hpp"

class SkillTree {
private:
    SkillTreeNode* root;
    
public:
    SkillTree();
    SkillTree(SkillTreeNode* root);
    ~SkillTree();

    SkillTreeNode* getRoot() const;
    void setRoot(SkillTreeNode* newRoot);

    vector<Skill> findChildSkill(const Skill& skill);
};

#endif