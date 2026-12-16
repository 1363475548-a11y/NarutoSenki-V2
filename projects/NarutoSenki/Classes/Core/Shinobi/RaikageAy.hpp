#pragma once
#include "Hero.hpp"

/**
 * RaikageAy (艾「四代目雷影」)
 * 开源版 Zx-Akito/NarutoSenki-V2 独立新角色
 * - 雷遁之铠：SKILL3 激活 15 秒雷铠强化，移速提升至 295，开启 _isArmored 霸体并切换 skill06~skill12
 * - 方向键同向高速突进：由 CharacterBase::setMove 结合 _lastMoveDirection 驱动雷我爆弹 / 雷虐水平
 */
class RaikageAy : public Hero
{
	void perform() override
	{
		_mainTarget = nullptr;
		findHeroHalf();

		tryBuyGear(GearType::Gear03, GearType::Gear02, GearType::Gear05);

		if (needBackToTowerToRestoreHP() ||
			needBackToDefendTower())
			return;

		if (_mainTarget && _mainTarget->isNotFlog())
		{
			Vec2 moveDirection;
			Vec2 sp = getDistanceToTarget();

			if (isFreeState())
			{
				if (_isCanOugis2 && !_isControlled && getGameLayer()->_isOugis2Game && _mainTarget->getDEF() < 5000 && !_mainTarget->_isArmored && _mainTarget->getState() != State::KNOCKDOWN && !_mainTarget->_isSticking)
				{
					if (abs(sp.x) > 84 || abs(sp.y) > 32)
					{
						moveDirection = sp.getNormalized();
						walk(moveDirection);
						return;
					}

					changeSide(sp);
					attack(OUGIS2);
					return;
				}
				else if (_isCanOugis1 && !_isControlled && _mainTarget->getDEF() < 5000)
				{
					if (abs(sp.x) > 72 || abs(sp.y) > 32)
					{
						moveDirection = sp.getNormalized();
						walk(moveDirection);
						return;
					}

					changeSide(sp);
					attack(OUGIS1);
					return;
				}
				else if (_isCanSkill3 && !_skillChangeBuffValue)
				{
					changeSide(sp);
					attack(SKILL3);
					return;
				}
				else if (abs(sp.x) < 160)
				{
					if (abs(sp.x) > 84 || abs(sp.y) > 32)
					{
						moveDirection = sp.getNormalized();
						walk(moveDirection);
						return;
					}

					if (_isCanSkill1 && _mainTarget->getDEF() < 5000)
					{
						changeSide(sp);
						attack(SKILL1);
					}
					else if (_isCanSkill2 && _mainTarget->getDEF() < 5000)
					{
						changeSide(sp);
						attack(SKILL2);
					}
					else
					{
						if (abs(sp.x) > 36 || abs(sp.y) > 32)
						{
							moveDirection = sp.getNormalized();
							walk(moveDirection);
							return;
						}

						if (_isCanGear03)
						{
							useGear(GearType::Gear03);
						}

						changeSide(sp);
						attack(NAttack);
					}

					return;
				}
			}
		}

		_mainTarget = nullptr;
		if (notFindFlogHalf())
			findTowerHalf();

		if (_mainTarget)
		{
			Vec2 moveDirection;
			Vec2 sp = getDistanceToTarget();

			if (abs(sp.x) > 36 || abs(sp.y) > 32)
			{
				moveDirection = sp.getNormalized();
				walk(moveDirection);
				return;
			}

			if (isFreeState())
			{
				if (_isCanSkill2 && _mainTarget->isFlog())
				{
					changeSide(sp);
					attack(SKILL2);
				}
				else if (_isCanSkill1 && _mainTarget->isFlog())
				{
					changeSide(sp);
					attack(SKILL1);
				}
				else
				{
					if (_isCanGear03)
					{
						useGear(GearType::Gear03);
					}
					changeSide(sp);
					attack(NAttack);
				}
			}

			return;
		}

		checkHealingState();
	}

	void changeAction() override
	{
		setWalkAction(createAnimation(skillSPC1Array, 10, true, false));
		setWalkSpeed(295);
		_originSpeed = 295;
		_isArmored = true;
		setColor(Color3B(210, 245, 255));
	}

	void resumeAction(float dt) override
	{
		setWalkAction(createAnimation(walkArray, 10, true, false));
		setWalkSpeed(235);
		_originSpeed = 235;
		_isArmored = false;
		setColor(Color3B(255, 255, 255));

		if (_state == State::WALK)
			idle();
		CharacterBase::resumeAction(dt);
	}

	void setActionResume() override
	{
		unschedule(schedule_selector(RaikageAy::resumeAction));
		setWalkAction(createAnimation(walkArray, 10, true, false));
		setWalkSpeed(235);
		_originSpeed = 235;
		_isArmored = false;
		setColor(Color3B(255, 255, 255));
		_skillChangeBuffValue = 0;
	}
};
