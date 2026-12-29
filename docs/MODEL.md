# Islamic Umm al-Qura Calendar — computational and historical model

| Field | Value |
| --- | --- |
| Stable provider ID | `islamic-umalqura` |
| Resource kind | `calendar` |
| Canonical compiled name | `Islamic Umm al-Qura Calendar.so` |
| Intended installation | `/System/Resources/Calendars/Islamic Umm al-Qura Calendar.so` |

## Maintained model

Bounded official-table-style Umm al-Qura month lookup for AH 1300–1600, without extrapolation.

## Historical scope / fidelity limitation

**Implemented interpretation:** Umm al-Qura table.

**Fidelity boundary:** The range includes retrospective tabulation; no dates outside the maintained table may be invented.

This is an account of the implemented model, not a claim that a particular mathematical projection was observed or officially used in every historical period. Where the source model uses approximations, retrospective continuation or external ICU/CLDR authorities, that distinction must remain explicit.

## Observable behaviour

The provider owns fields, localized formatting, period starts and navigation. Field extraction determines the supported date domain; every other operation must reject the same invalid input. Switching calendar presentation cannot rewrite canonical instants or event ordering.

## Unsupported inputs and reproducibility

Missing providers are unavailable; consumers must not substitute a different provider with a similar name. Malformed or out-of-range inputs must return an explicit failure without modifying outputs. Module metadata must convey its true ID and kind, independent of filename ordering.

## Provenance

The model and boundary above are documented from the current resource build map, Calendar model matrix and Common historical-fidelity audit. Independent qualification and unresolved limitations are now recorded in [the forensic audit](FORENSIC-AUDIT.md).

- [Libraries/Common temporal sources](https://github.com/Infiltrator-Projects/Libraries/tree/main/resources/temporal)
- [Current canonical build catalogue](https://github.com/Infiltrator-Projects/Libraries/blob/main/resources/temporal/Makefile)
- [Calendar chronology and clock models](https://github.com/Infiltrator-Projects/Calendar/blob/main/docs/MODELS.md)
- [Historical fidelity audit](https://github.com/Infiltrator-Projects/Libraries/blob/main/docs/TEMPORAL_HISTORICAL_FIDELITY.md)
- [Temporal discovery and executable provider ABI](https://github.com/Infiltrator-Projects/Libraries/blob/main/docs/TEMPORAL_PROVIDERS.md)

## Source copy status

The model-specific implementation and required helpers are now copied into this repository. Its behaviour was compared with the original Common 1.19.78 provider; this adds copy-regression evidence, not a new independent historical audit. See [source provenance](../SOURCE.md) and [validation results](../VALIDATION-RESULTS.json). The original Common implementation remains in place.

## Reference-policy follow-up

The chronology remains unchanged. See [reference-policy investigation](REFERENCE-POLICY.md) for the matching current-service-harvest dataset, unavailable live primary verification and remaining HijriDate publication/revision conflict.

## Display and dependencies

The module uses its own calculated fields for all five display formats. It uses GLib and the system C library, with no ICU build or runtime requirement. Month and era data are part of the provider. English is the fallback for calendar-specific names without a matching translation.
