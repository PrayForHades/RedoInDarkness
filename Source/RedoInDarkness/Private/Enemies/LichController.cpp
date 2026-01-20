#include "Enemies/LichController.h"
#include "Enemies/Lich.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BehaviorTree.h"

ALichController::ALichController()
{

}

void ALichController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (InPawn == nullptr) return;

	/*ALich* Lich = Cast<ALich>(InPawn);
	if (Lich)
	{

	}*/
}