#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"

// Tortollan 126 / Satyr 117 / Quillboar 108 racials (spells from C:/CoA-Build/tsq/gen_racials.py). Satyr's Charge, Shell Up and the
// passives are plain spell data; these two need code.
enum TsqRacials
{
    SPELL_CHILD_OF_THE_TIDES   = 15001261,   // effect 1: +30% swim speed, only out of combat
    SPELL_BRISTLING_RETALIATION = 15001084,  // dummy: the Warrior's Retaliation for 3 sec
    SPELL_RETALIATION          = 20230,
    RETALIATION_MS             = 3000,
};

// Bristling Retaliation: the real Retaliation (its proc and counterattack scripts stay the Warrior's), cut to 3 sec
class spell_quillboar_retaliation : public SpellScript
{
    PrepareSpellScript(spell_quillboar_retaliation);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;
        caster->CastSpell(caster, SPELL_RETALIATION, true);
        if (Aura* aura = caster->GetAura(SPELL_RETALIATION, caster->GetGUID()))
        {
            aura->SetMaxDuration(RETALIATION_MS);
            aura->SetDuration(RETALIATION_MS);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_quillboar_retaliation::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// Child of the Tides: the swim speed effect is zeroed while in combat and restored when combat ends
class tsq_tortollan_tides : public PlayerScript
{
public:
    tsq_tortollan_tides() : PlayerScript("tsq_tortollan_tides", { PLAYERHOOK_ON_PLAYER_ENTER_COMBAT, PLAYERHOOK_ON_PLAYER_LEAVE_COMBAT }) { }

    static void Set(Player* player, bool combat)
    {
        if (AuraEffect* swim = player->GetAuraEffect(SPELL_CHILD_OF_THE_TIDES, EFFECT_1))
            swim->ChangeAmount(combat ? 0 : swim->GetSpellInfo()->Effects[EFFECT_1].CalcValue(player));
    }

    void OnPlayerEnterCombat(Player* player, Unit* /*enemy*/) override { Set(player, true); }
    void OnPlayerLeaveCombat(Player* player) override { Set(player, false); }
};

void AddSC_tsq_racials()
{
    RegisterSpellScript(spell_quillboar_retaliation);
    new tsq_tortollan_tides();
}
