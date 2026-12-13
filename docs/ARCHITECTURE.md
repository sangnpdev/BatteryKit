# ARCHITECTURE

Modular executable: core configuration/models, Windows providers, Direct2D window and native settings. One cancellable polling worker serializes all discovery. Provider exceptions are isolated. No per-device threads. UI receives posted snapshots. Windows SDK JSON avoids an external dependency.
