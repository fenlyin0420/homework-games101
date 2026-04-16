#include <iostream>
#include <vector>

#include "CGL/vector2D.h"

#include "mass.h"
#include "rope.h"
#include "spring.h"

namespace CGL {

    Rope::Rope(Vector2D start, Vector2D end, int num_nodes, float node_mass, float k, vector<int> pinned_nodes)
    {
        // Create masses along the rope from start to end
        for (int i = 0; i < num_nodes; i++) {
            Vector2D pos = start + (end - start) * ((double)i / ((double)num_nodes - 1.0));
            masses.push_back(new Mass(pos, node_mass, false));
        }

        // Create springs between consecutive masses
        for (int i = 0; i < num_nodes - 1; i++) {
            springs.push_back(new Spring(masses[i], masses[i + 1], k));
        }

        // Set pinned nodes
        for (auto &i : pinned_nodes) {
            masses[i]->pinned = true;
        }
    }

    void Rope::simulateEuler(float delta_t, Vector2D gravity)
    {
        // Semi-implicit Euler method with damping
        for (auto &s : springs)
        {
            // Hooke's law: F = -k * (|b-a| - rest_length) * normalize(b-a)
            auto mod_ab = (s->m1->position - s->m2->position).norm();
            s->m1->forces += -s->k * (s->m1->position - s->m2->position) / mod_ab * (mod_ab - s->rest_length);
            s->m2->forces += -s->k * (s->m2->position - s->m1->position) / mod_ab * (mod_ab - s->rest_length);
        }

        for (auto &m : masses)
        {
            if (!m->pinned)
            {
                // Add gravity force
                Vector2D gravity_force = gravity * m->mass;
                m->forces += gravity_force;

                // Semi-implicit Euler: update velocity first, then position
                Vector2D acceleration = m->forces / m->mass;
                m->velocity += acceleration * delta_t;

                // Add damping (damping factor 0.00005)
                m->velocity *= (1.0f - 0.00005f);

                m->position += m->velocity * delta_t;
            }

            // Reset all forces on each mass
            m->forces = Vector2D(0, 0);
        }
    }

    void Rope::simulateVerlet(float delta_t, Vector2D gravity)
    {
        // Explicit Verlet with force-based approach and damping
        for (auto &s : springs)
        {
            // Hooke's law
            auto mod_ab = (s->m1->position - s->m2->position).norm();
            s->m1->forces += -s->k * (s->m1->position - s->m2->position) / mod_ab * (mod_ab - s->rest_length);
            s->m2->forces += -s->k * (s->m2->position - s->m1->position) / mod_ab * (mod_ab - s->rest_length);
        }

        float damping_factor = 0.00005;
        for (auto &m : masses)
        {
            if (!m->pinned)
            {
                Vector2D temp_position = m->position;
                // Verlet integration with damping
                auto a = m->forces / m->mass + gravity;
                m->position = temp_position + (1 - damping_factor) * (temp_position - m->last_position) + a * delta_t * delta_t;
                m->last_position = temp_position;
            }

            // Reset all forces on each mass
            m->forces = Vector2D(0, 0);
        }
    }
}
