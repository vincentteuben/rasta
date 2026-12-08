# Rules

- Keep the library small, portable and independent of hardware and OS.
- Public contracts live in `include/`; implementation lives in `src/`.
- Provide a working example for every public interface.
- Test through the public interface; tests must run headless.
- Compare output with reference files where appropriate.
- Do not change reference files to hide regressions.
- Run all tests before committing changes.
