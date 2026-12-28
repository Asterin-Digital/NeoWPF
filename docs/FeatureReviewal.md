# NeoWPF Feature Review

Every proposed feature must go through these four decisions before implementation.

## 1. Do I actually want this in NeoWPF?

- Does it fit the direction of the project?
- Does it belong in NeoWPF, or would it be better suited elsewhere?
- Am I adding it because I genuinely want it, or just because I can?

## 2. Is it useful, and would I actually use it?

- Does it solve a real problem?
- Does it cover a use case I care about?
- Would I realistically use it in my own applications?
- Does it add meaningful functionality?
- Is maintaining it worth the effort?

## 3. Is the idea and plan behind it good enough?

- Is the problem clearly understood?
- Is the proposed solution actually appropriate?
- Have I checked whether existing functionality already covers it?
- Have I considered simpler alternatives?
- Are edge cases, failure scenarios and potential weaknesses accounted for?
- Is there a clear implementation and testing plan?
- Are there any unresolved questions that could affect the design?

## 4. Does it follow my standards and conventions?

- Does it fit the existing architecture?
- Does it follow established naming, layout and coding conventions?
- Is the public API consistent with the rest of NeoWPF?
- Are ownership, lifetime and threading handled correctly?
- Are platform-specific implementations kept in the appropriate places?
- Does it avoid unnecessary abstractions, dependencies and complexity?
- Does it introduce technical debt or unwanted maintenance?

## Final Decision

- **Approved:** All four decisions are Yes. The feature can proceed.
- **Needs Revision:** The idea is worth keeping, but something needs to change.
- **Rejected:** The feature does not belong in NeoWPF or is not worth implementing.
- **Deferred:** The feature may be worth revisiting later.
