#include "YamatoCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"

AYamatoCharacter::AYamatoCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    // Character rotation
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    // Character movement
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 400.f;
    GetCharacterMovement()->JumpZVelocity = 500.f;
    GetCharacterMovement()->AirControl = 0.35f;

    // Spring arm
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));

    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 350.f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->SetRelativeLocation(FVector(0.f, 0.f, 50.f));

    // Third-person camera
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));

    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

    FollowCamera->bUsePawnControlRotation = false;
}

void AYamatoCharacter::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);

    if (!EnhancedInput)
    {
        return;
    }

    if (MoveAction)
    {
        EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AYamatoCharacter::Move);
    }

    if (LookAction)
    {
        EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered,this,&AYamatoCharacter::Look);
    }
    
    if (LookActionGamepad)
    {
        EnhancedInput->BindAction(LookActionGamepad, ETriggerEvent::Triggered, this, &AYamatoCharacter::Look);
    }

    if (JumpAction)
    {
        EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);

        EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

        EnhancedInput->BindAction(JumpAction, ETriggerEvent::Canceled, this, &ACharacter::StopJumping);
    }
    
    if (AimAction)
    {
        EnhancedInput->BindAction(AimAction, ETriggerEvent::Started, this, &AYamatoCharacter::StartAim);
        
        EnhancedInput->BindAction(AimAction, ETriggerEvent::Completed, this, &AYamatoCharacter::StopAim);
        
        EnhancedInput->BindAction(AimAction, ETriggerEvent::Canceled, this, &AYamatoCharacter::StopAim);
    }
}

void AYamatoCharacter::BeginPlay()
{
    Super::BeginPlay();
    
    // The values when exploring, not when aiming with gun. The values will change when aiming with gun or bow/arrow
    ExploreArmLength = CameraBoom->TargetArmLength;
    ExploreSocketOffset = CameraBoom->SocketOffset;
    ExploreFOV = FollowCamera->FieldOfView;
    ExploreWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;
}

void AYamatoCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    
    const float TargetAlpha = bIsAiming ? 1.f : 0.f;
    if (AimAlpha == TargetAlpha)
    {
        return;
    }
    
    AimAlpha = FMath::FInterpConstantTo(AimAlpha, TargetAlpha, DeltaTime, 4.0f);
    const float Blend = FMath::SmoothStep(0.f, 1.f, AimAlpha);
    
    CameraBoom->TargetArmLength = FMath::Lerp(ExploreArmLength, AimArmLength, Blend);
    CameraBoom->SocketOffset = ExploreSocketOffset + AimShoulderOffset * Blend;
    FollowCamera->SetFieldOfView(FMath::Lerp(ExploreFOV, AimFOV, Blend));
}

void AYamatoCharacter::Move(const FInputActionValue& Value)
{
    if (!Controller)
    {
        return;
    }

    const FVector2D MovementVector = Value.Get<FVector2D>();

    const FRotator ControlRotation = Controller->GetControlRotation();

    const FRotator YawRotation(0.f, ControlRotation.Yaw, 0.f);

    const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

    const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    AddMovementInput(ForwardDirection, MovementVector.Y);
    AddMovementInput(RightDirection, MovementVector.X);
}

void AYamatoCharacter::Look(const FInputActionValue& Value)
{
    const FVector2D LookVector = Value.Get<FVector2D>();

    AddControllerYawInput(LookVector.X);
    AddControllerPitchInput(-LookVector.Y);
}

void AYamatoCharacter::LookGamepad(const FInputActionValue& Value)
{
    const FVector2D LookVector = Value.Get<FVector2D>();

    AddControllerYawInput(LookVector.X);
    AddControllerPitchInput(LookVector.Y);
}

void AYamatoCharacter::StartAim()
{
    SetAiming(true);
}

void AYamatoCharacter::StopAim()
{
    SetAiming(false);
}

void AYamatoCharacter::SetAiming(bool bNewAiming)
{
    bIsAiming = bNewAiming;
    
    UCharacterMovementComponent* Movement = GetCharacterMovement();
    Movement->bOrientRotationToMovement = !bIsAiming;
    Movement->bUseControllerDesiredRotation = bIsAiming;
    Movement->MaxWalkSpeed = bIsAiming ? ExploreWalkSpeed * 0.6f : ExploreWalkSpeed;
    
}