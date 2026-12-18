# AltirOS 0.9.9 · Code review

**English** | [Español](INFORME-REVISION-0.9.9.es.md)

## Verdict

Keep 0.9.9 as the release candidate. Local tests confirmed no release blocker. The stable release requires physical device validation. Component review and targeted tests cannot certify security or the visual layout of every screen.

## Findings and fixes

| Priority | Evidence before the change | Fix and verification |
|---|---|---|
| Important | AltirOS.ino read the RTC directly during portal operation and wake scheduling. Invalid readings could reach minute calculations. | sampleClock99 checks dates from 2000 to 2099, time and seconds before publishing a sample. It recomputes the weekday. Tests covered boundaries, February and invalid months. |
| Important | Online.cpp saved the new city before removing weather92 and ignored removal failures. | Invalidation now precedes profile changes. A failed removal preserves the old profile. A subsequent write failure can leave an empty cache requiring another sync. Tests simulated both failures and unchanged locations. Offset write failures are now reported. |
| Important | Restored hunger and waste could exceed the five available pet sprite states. | Each value is capped at 4 on load without changing the storage format. Tests covered all 256 byte values. |
| Moderate | The SDK generated duplicate IDs for abcdefghijk-app. Global replacement could also change the ritmo ID. | Assign identifiers by field and keep the app ID distinct. Both projects were generated and validated. |
| Moderate | The simulated timer kept its start time after expiry, leaving indicators active. Pending alerts could survive a reset. | Expiry now stops the timer. Reset clears alerts, splits, edits and callbacks. Tests covered expiry, repeat and reset. |
| Minor | Activity used a decimal comma in English. | Firmware and simulator use a decimal point in English and a comma in Spanish. Physical display inspection remains open. |

## Coverage and limitations

- Firmware, navigation, alarms, timer, sleep and activity. Review covered boot, persistence, calendar, wake scheduling, alerts, refresh and display paths. A deadline test checks an earlier snooze takes priority over the timer.
- Portal and weather. Review covered origin restrictions, credential separation and profile changes. The local portal uses HTTP and stores the home password in preferences without additional AltirOS encryption. No physical phone was used.
- Storage and plugins. Tests covered simulated recovery, validators, 18 packages including fixtures and altered copies. CRC checks integrity. Official modules also use SHA-256 verification. Arbitrary external package authorship is unauthenticated.
- SDK, Berry, Studio, simulator and languages. Tests covered all 1440 Berry minutes, bilingual export and import, module labels and 22 Tarot readings. Declarative text bounds were checked. Third-party code was not reviewed line by line. Peak runtime RAM remains unmeasured.

## Reproduction

Run `python3 tests/run99.py` and `python3 tests/docs_parity.py` from the repository root. Use the [build command](Documentacion-tecnica.md) for Watchy v2.0 with Huge APP. Local tests do not write to the watch.

## Remaining checks before 1.0.0

1. Verify language and face selection after a restart. Inspect Brisa and Ritmo, dates, distance and long titles in both languages.
2. Change cities from the phone. Verify the previous forecast stays cleared and a sync loads new data.
3. Check alerts during portal use, sleep, minute changes and the two-minute timeout outside the portal and WiFi menu.
4. Compare discharge over 24 hours under equivalent conditions and observe free RAM during WiFi and HTTPS use.
5. Test safe mode and plugin reactivation with copies of the files. Reserve destructive tests for a backed-up device.
