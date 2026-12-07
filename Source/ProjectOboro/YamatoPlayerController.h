#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "YamatoPlayerController.generated.h"

class UInputMappingContext;

UCLASS()
class PROJECTOBORO_API AYamatoPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> GameplayMappingContext;
};