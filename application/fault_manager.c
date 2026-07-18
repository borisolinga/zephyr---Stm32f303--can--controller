#include "fault_manager.h"

#include <stddef.h>

/*
 * Vérifie que le masque contient au moins un défaut connu
 * et aucun bit non défini.
 */
static bool fault_mask_is_valid(fault_mask_t faults)
{
    if (faults == FAULT_NONE) {
        return false;
    }

    return (
        faults &
        (fault_mask_t)(~(fault_mask_t)FAULT_ALL)
    ) == FAULT_NONE;
}

void fault_manager_init(struct fault_manager *manager)
{
    if (manager == NULL) {
        return;
    }

    manager->active_faults = FAULT_NONE;
    manager->latched_faults = FAULT_NONE;
}

enum fault_manager_result fault_manager_report(
    struct fault_manager *manager,
    fault_mask_t faults)
{
    if ((manager == NULL) ||
        !fault_mask_is_valid(faults)) {
        return FAULT_MANAGER_INVALID_ARGUMENT;
    }

    /*
     * Le défaut devient actif et mémorisé.
     */
    manager->active_faults |= faults;
    manager->latched_faults |= faults;

    return FAULT_MANAGER_OK;
}

enum fault_manager_result fault_manager_clear_active(
    struct fault_manager *manager,
    fault_mask_t faults)
{
    if ((manager == NULL) ||
        !fault_mask_is_valid(faults)) {
        return FAULT_MANAGER_INVALID_ARGUMENT;
    }

    /*
     * Supprime uniquement la cause active.
     * Le défaut mémorisé reste présent.
     */
    manager->active_faults &=
        (fault_mask_t)(~faults);

    return FAULT_MANAGER_OK;
}

enum fault_manager_result fault_manager_reset(
    struct fault_manager *manager)
{
    if (manager == NULL) {
        return FAULT_MANAGER_INVALID_ARGUMENT;
    }

    /*
     * Un reset est interdit tant qu'une cause
     * de défaut est encore active.
     */
    if (manager->active_faults != FAULT_NONE) {
        return FAULT_MANAGER_RESET_DENIED;
    }

    /*
     * Le système est sûr : les défauts mémorisés
     * peuvent être effacés.
     */
    manager->latched_faults = FAULT_NONE;

    return FAULT_MANAGER_OK;
}

fault_mask_t fault_manager_get_active(
    const struct fault_manager *manager)
{
    if (manager == NULL) {
        return FAULT_NONE;
    }

    return manager->active_faults;
}

fault_mask_t fault_manager_get_latched(
    const struct fault_manager *manager)
{
    if (manager == NULL) {
        return FAULT_NONE;
    }

    return manager->latched_faults;
}

bool fault_manager_has_active_faults(
    const struct fault_manager *manager)
{
    return fault_manager_get_active(manager) !=
           FAULT_NONE;
}

bool fault_manager_has_latched_faults(
    const struct fault_manager *manager)
{
    return fault_manager_get_latched(manager) !=
           FAULT_NONE;
}