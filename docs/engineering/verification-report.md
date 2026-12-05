# Verification report

## Initial implementation commit fd19be8cbd11cf95a2b512ce77e3652c76ee1721

Pull request workflow: https://github.com/Notoriousjayy/stanford-graphbase/actions/runs/47574609753

- GCC build, regression, legacy tests and demo steps succeeded.
- Clang build, regression, legacy tests and demo succeeded.
- CMake build and CTest succeeded.
- Clang ASan/UBSan with leak detection succeeded on the exercised tests.
- Legacy test log reports 32 passed, 0 failed (not README's historical 49).
- GCC emitted two format-overflow warnings in compound graph identifiers.
- Checkout v4 emitted a Node 20 deprecation warning.

Follow-up: bounded compound ID construction with regression cases, checkout v7.0.1 pinned to verified commit 3d3c42e5aac5ba805825da76410c181273ba90b1, and warnings-as-errors for baseline Make/CMake builds. Verification of the follow-up commit is pending. The original results do not prove that other defects are absent. Full differential, fuzz, coverage, CodeQL and portability tests are still outstanding.
