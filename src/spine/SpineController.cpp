#include "spine/SpineController.h"

namespace Spinewise {

    void SpineController::apply(const SpineParams& params, bool animate)
    {
        m_params = params;
        m_params.clampValues();

        m_deformer.applyDeformation(m_params, animate);
        ++m_revision;
    }

    void SpineController::replayTransition()
    {
        m_deformer.applyDeformation(m_params, true);
    }

    void SpineController::reset()
    {
        apply(SpineParams{}, false);
    }

    void SpineController::update(float dt)
    {
        m_deformer.update(dt);
    }

} // namespace Spinewise
