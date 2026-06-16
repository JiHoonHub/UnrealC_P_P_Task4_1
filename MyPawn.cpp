#include "MyPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

// 컴포넌트 생성, 계층 구조 설정
AMyPawn::AMyPawn()
{
	// 충돌 컴포넌트 RootComponent로 설정
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	RootComponent = Capsule;
    
	// 메쉬, 카메라 컴포넌트 계층 구조 부착
	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
    
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	
	// 물리 시뮬레이션 비활성화 (물리 대신 코드로 직접 제어)
	Capsule->SetSimulatePhysics(false);
	Mesh->SetSimulatePhysics(false);
}

// 입력 매핑 컨텍스트
void AMyPawn::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (PC)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = 
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (IMC) // IMC가 할당되었는지 확인
			{
				Subsystem->AddMappingContext(IMC, 0);
			}
		}
	}
}

// 입력 액션 바인딩
void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EI = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EI->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AMyPawn::Move);
		EI->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AMyPawn::Look);
	}
}

// 프레임 독립적인 이동 구현
void AMyPawn::Move(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	if (Input.IsZero()) return;
	
	// Pawn의 회전 방향을 기준으로 Forward/Right 벡터
	FVector Forward = GetActorForwardVector();
	FVector Right = GetActorRightVector();
	
	// 평면 이동 제어 (Z축 제거)
	Forward.Z = 0.0f;
	Right.Z = 0.0f;
	Forward.Normalize();
	Right.Normalize();
    
	// DeltaTime을 사용한 프레임 독립적 이동 처리
	FVector Movement = (Forward * Input.X) + (Right * Input.Y);
	AddActorWorldOffset(Movement * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
}

void AMyPawn::Look(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	float DT = GetWorld()->GetDeltaSeconds();
    
	// 캐릭터 회전과 카메라 상하 회전 직접 계산
	Yaw += Input.X * RotationSpeed * DT;
	Pitch += Input.Y * RotationSpeed * DT;
	Pitch = FMath::Clamp(Pitch, -80.0f, 80.0f);
    
	// 엔진 컨트롤러 함수 미사용 및 직접 제어 적용
	SetActorRotation(FRotator(0.0f, Yaw, 0.0f));
	SpringArm->SetRelativeRotation(FRotator(Pitch, 0.0f, 0.0f));
}