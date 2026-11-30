#include "object/actor/actor.h"

actor::actor() {

	parentActor = nullptr;
	childActors.reserve(sizeof(actor) * 10);


}

actor::actor(actor* parent) {

	parentActor = parent;

}
