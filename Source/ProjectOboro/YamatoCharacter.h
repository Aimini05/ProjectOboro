#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "YamatoCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;

UCLASS()
class PROJECTOBORO_API AYamatoCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AYamatoCharacter();

protected:
	virtual void SetupPlayerInputComponent(
		UInputComponent* PlayerInputComponent
	) override;
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookActionGamepad;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> AimAction;
	
	UPROPERTY(BlueprintReadOnly, Category = "Aim")
	bool bIsAiming = false;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aim|Camera")
	float AimArmLength = 200.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Aim|Camera")
	FVector AimShoulderOffset = FVector(0.0f, 55.0f, 10.0f);
	
	UPROPERTY(EditDefaultsOnly, Category = "Aim|Camera")
	float AimFOV = 7.0f;
	
	

private:
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void LookGamepad(const FInputActionValue& Value);
	
	void StartAim();
	void StopAim();
	void SetAiming(bool bNewAiming);
	
	float ExploreArmLength = 0.f;
	FVector ExploreSocketOffset = FVector::ZeroVector;
	float ExploreFOV = 0.f;
	float ExploreWalkSpeed = 0.f;
	float AimAlpha = 0.f;
	
	
	//void Aim(const FInputActionValue& Value);

};