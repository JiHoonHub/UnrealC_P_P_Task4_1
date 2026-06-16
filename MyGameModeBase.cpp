#include "MyGameModeBase.h"
#include "MyPawn.h"

AMyGameModeBase::AMyGameModeBase()
{
	// DefaultPawnClass를 본인이 만든 Pawn으로 지정
	// 레벨 시작 시 BP_MyPawn을 자동으로 스폰
	DefaultPawnClass = AMyPawn::StaticClass();
}