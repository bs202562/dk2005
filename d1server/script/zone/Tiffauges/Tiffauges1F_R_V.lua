-- 뱀파이어용  티포쥬 1F 현세

dofile("../../script/zone/Tiffauges/Tiffauges1F_R.lua")

function GetRace()
	return "Vampire"
end

function OnBeforeEnterZone(Creature)
	
	if not DEScript:IsVampire(Creature) then
		DEScriptZone:SendSystemMessage(Creature, 0, "해당 종족만 진입이 가능합니다.")
		
		return false;
	end

	PlayerLevel = DEScript:GetLevel(Creature)
	AdvLevel = DEScript:GetAdvancementClassLevel(Creature)
	
	if (PlayerLevel + AdvLevel ) < 130 then
		DEScriptZone:SendSystemMessage(Creature, 0, "레벨이 낮아 진입할 수 없습니다.")
		
		return false
	end
	
	return true;	
end

function OnAfterEnterZone(Creature)

end

function OnBeforeLeaveZone(Creature)

end

function OnAfterLeaveZone(Creature)

end