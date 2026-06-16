#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"

UCLASS()
class UNREALC_P_P_TASK4_1_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()


public:
	// 생성자에서 DefaultPawnClass를 지정
	AMyGameModeBase();
};