// Fill out your copyright notice in the Description page of Project Settings.


#include "CppCharacter.h"

// Sets default values
ACppCharacter::ACppCharacter()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACppCharacter::BeginPlay()
{
	Super::BeginPlay();

	SetActorLocation(FVector(0.f, 50.f, 0.f));
    for (int i = 0; i < 10; i++) {
        // 이전 위치 저장 (이동 거리 계산용)
        FVector PrevLocation = GetActorLocation();

        // 랜덤 이동 + 회전
        float RandomDistance = FMath::RandRange(10.f, 100.f);
        float RandomAngle = FMath::RandRange(-180.f, 180.f);
        Move(RandomDistance);
        Turn(RandomAngle);

        // 현재 위치
        FVector CurrentLocation = GetActorLocation();

        // 이동 거리 누적
        TotalDistance += FVector::Dist(PrevLocation, CurrentLocation);

        // 1. 현재 좌표 + 몇 번째 이동인지 출력
        FString MoveLog = FString::Printf(
            TEXT("[%d / 10회] X: %.1f, Y: %.1f, Z: %.1f"),
            i + 1,
            CurrentLocation.X,
            CurrentLocation.Y,
            CurrentLocation.Z
        );
        if (GEngine) {
            GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Yellow, MoveLog);
        }
        // 2. 50% 확률 이벤트
        if (FMath::FRand() < 0.5f) { // 0.0 ~ 1.0 사이 랜덤값이 0.5 미만이면
            TriggerEvent();
            EventCount++;
        }
    }

    // 3. 최종 리포트 출력
    FString Report = FString::Printf(
        TEXT("===== 최종 리포트 =====\n총 이동 거리: %.1f\n총 이벤트 발생: %d회"),
        TotalDistance,
        EventCount
    );
    GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Green, Report);
}

// Called every frame
void ACppCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACppCharacter::Move(float Distance) {
    // 현재 위치 가져오기
    FVector CurrentLocation = GetActorLocation();

    // 앞 방향으로 Distance만큼 이동
    FVector NewLocation = CurrentLocation + GetActorForwardVector() * Distance;

    // 위치 적용
    SetActorLocation(NewLocation);
}

void ACppCharacter::Turn(float Angle) {
    // 현재 회전값 가져오기
    FRotator CurrentRotation = GetActorRotation();

    // Yaw(좌우 회전)에 Angle 더하기
    FRotator NewRotation = CurrentRotation + FRotator(0.f, Angle, 0.f);

    // 회전 적용
    SetActorRotation(NewRotation);
}

void ACppCharacter::TriggerEvent() {
    // 여기에 나만의 이벤트 로직 넣으면 돼
    // 예시로 색깔 바꾸는 메시지 출력
    GEngine->AddOnScreenDebugMessage(
        -1, 3.f, FColor::Red,
        TEXT("이벤트 발생")
    );
}