#ifndef __SKILLTREE__HPP__
#define __SKILLTREE__HPP__

#include "SkillTreeNode.hpp"
#include "SkillRegistry.hpp"
#include "../config/FileReader.hpp"

class SkillTree {
private:
    shared_ptr<SkillTreeNode> root;
    
public:
    SkillTree();
    SkillTree(shared_ptr<SkillTreeNode> root);
    ~SkillTree();

    static SkillTree growTreeFromFile(const string& filePath);

    shared_ptr<SkillTreeNode> getRoot();
    void setRoot(shared_ptr<SkillTreeNode> newRoot);

    vector<Skill*> findLearnable(const vector<Skill*> knownSkills);
    bool isForgettable(Skill* skill, const vector<Skill*> knownSkills);

    void addChild(const string& childId, const string& parentId);

    shared_ptr<SkillTreeNode> findNodeWithSkill(const string& skill);
    vector<shared_ptr<Skill>> findChildSkill(const string& skill);

    void display();
};

#endif