#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "MyPawn.generated.h"

// 전방 선언 : 컴파일 최적화, 의존성 관리
class UInputMappingContext;
class UInputAction;
class UCapsuleComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class UNREALC_P_P_TASK4_1_API AMyPawn : public APawn
{
	GENERATED_BODY()

public:
	AMyPawn();

protected:
	// 컴포넌트 추가
	UPROPERTY(VisibleAnywhere) class UCapsuleComponent* Capsule;
	UPROPERTY(VisibleAnywhere) class USkeletalMeshComponent* Mesh;
	UPROPERTY(VisibleAnywhere) class USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere) class UCameraComponent* Camera;

	// 입력 액션 선언
	UPROPERTY(EditAnywhere, Category = "Input") class UInputMappingContext* IMC;
	UPROPERTY(EditAnywhere, Category = "Input") class UInputAction* IA_Move;
	UPROPERTY(EditAnywhere, Category = "Input") class UInputAction* IA_Look;
	
	// 직업 제어를 위한 회전 변수 선언
	float Yaw = 0.0f;
	float Pitch = 0.0f;

	UPROPERTY(EditAnywhere) float MoveSpeed = 600.0f;
	UPROPERTY(EditAnywhere) float RotationSpeed = 100.0f;

	// 이동 및 회전 함수 정의
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	
	// 입력 시스템 바인딩
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};