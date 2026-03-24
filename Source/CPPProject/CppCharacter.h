// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CppCharacter.generated.h"

UCLASS()
class CPPPROJECT_API ACppCharacter : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACppCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	// 추가할 함수들
	void Move(float Distance);  // 이동
	void Turn(float Angle);     // 회전
	void TriggerEvent(); // 이벤트 함수

private:
	float TotalDistance = 0.f;  // 총 이동 거리
	int EventCount = 0;         // 총 이벤트 발생 횟수

};
