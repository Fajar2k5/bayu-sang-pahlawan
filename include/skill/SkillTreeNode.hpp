#ifndef __SKILLTREENODE__HPP__
#define __SKILLTREENODE__HPP__

#include "Skill.hpp"

class SkillTreeNode {
private:
    shared_ptr<Skill> skill;
    shared_ptr<SkillTreeNode> self;
    shared_ptr<SkillTreeNode> parent;
    vector<shared_ptr<SkillTreeNode>> children;

public:
    SkillTreeNode();
    SkillTreeNode(shared_ptr<Skill> skill);
    ~SkillTreeNode();

    shared_ptr<Skill> getSkill() const;
    shared_ptr<SkillTreeNode> getSelf() const;
    void setSelf(shared_ptr<SkillTreeNode> self);
    shared_ptr<SkillTreeNode> getParent() const;
    void setParent(shared_ptr<SkillTreeNode> parent);
    vector<shared_ptr<SkillTreeNode>> getChildren() const;
    void addChild(shared_ptr<SkillTreeNode> child);

    bool hasSkillList(const vector<Skill*>& skillList);
    shared_ptr<SkillTreeNode> findNodeWithSkill(const string& skillId);

    int display(int depth = 0, int line = 0, int maxLength = 0, int space = 0, string prefix = "");

private:
    string padCenter(const string& str, int totalWidth);
};

#endif