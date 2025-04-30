#include "/home/salmanhaniff/Tubes1_OOP/if2010-2425-tubes-1-ktl/if2010-2425-tubes-1-ktl/include/unit/character/assassin.hpp"
#include "/home/salmanhaniff/Tubes1_OOP/if2010-2425-tubes-1-ktl/if2010-2425-tubes-1-ktl/include/unit/character/berserker.hpp"
#include "/home/salmanhaniff/Tubes1_OOP/if2010-2425-tubes-1-ktl/if2010-2425-tubes-1-ktl/include/unit/character/fighter.hpp"
#include "/home/salmanhaniff/Tubes1_OOP/if2010-2425-tubes-1-ktl/if2010-2425-tubes-1-ktl/include/unit/character/mage.hpp"
#include "/home/salmanhaniff/Tubes1_OOP/if2010-2425-tubes-1-ktl/if2010-2425-tubes-1-ktl/include/unit/character/necromancer.hpp"
#include "/home/salmanhaniff/Tubes1_OOP/if2010-2425-tubes-1-ktl/if2010-2425-tubes-1-ktl/include/skill/Skill.hpp"
#include "/home/salmanhaniff/Tubes1_OOP/if2010-2425-tubes-1-ktl/if2010-2425-tubes-1-ktl/include/effect/Effect.hpp"


int main()
{
    Necromancer rafixan = Necromancer();
    Fighter judhi = Fighter();
    rafixan.display();
    judhi.display();
    rafixan.attack(judhi);
    judhi.display();
    return 0;
}