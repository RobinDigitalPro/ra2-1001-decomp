# inl1 proposals (2026-12-02)

1. GUIDE line (from LESSONS 1-3): "Before keeping a pointer local (L133) or a per-site helper copy, measure the callee
   (level2_fesize) and port the community HELPER body together with its callers: a callee at 160-174 units means the 1.001 text was
   slightly larger (Westwood `!= NULL`, single exit); a shared-header form must be judged with the community caller texts, not
   against callers tuned to the old form (::Direction explicit DirType, ballistic.h, inl1)."
2. A size sweep of every remaining PTR callee (16 lines) and inline twin (7): fesize each, list those within 1-10 units of 174 or
   of 40, and try the natural Westwood spellings (NULL comparisons, single exit, braces) first. Planning_Hover (168) is the
   nearest open one.
3. End phase: solve Print_CRCs once under the final header set, then apply the held-back true header forms in one batch:
   tube.h Get_Exit / Get_Count (walk.cpp and mech.cpp lose their file-local readers; gauge in HELPERS.md 7), the velocity.h planar
   constructor (removes the bullet.cpp per-TU switch) and the mono.h Clear model. Gauge Print_CRCs with dead locals in
   Extract_Compressed_Events (inl1 tools/qgauge.py --local), not with file-scope enums.
4. Port pass with L97 on the other LOCAL / CONV families that have community bodies: missile.cpp Projectile_Motion (needs
   TVelocity3D::Magnitude and the planar constructor, i.e. after 3), tactical / isotype / xsurface "meastes form" STEERING lines
   (relabel those that are the community text as "community form" rather than steering, or re-test without them).
5. Tooling: extend level2_fesize with a `--member Class::Name` mode (private members cannot be probed from a free function today:
   MapClass::Spring_Low_Bridge2_Destroyed_*), and have it delete its `_fes.cpp` / `_w4.obj` on every exit path.
6. Community: COMMUNITY_NOTES.md (neutral) answers the OpenTS brief's questions 2/3/8/9 in part (Direction, Ballistic_Move,
   size-limit callees, Collapse_White_Space, Point3D sum order, tube members); posting is the user's decision.
