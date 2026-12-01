#pragma once

// Monostate: every instance sees the same settings, because they are stored in a static attribute.
class DiagnosticsSettings {
	static bool s_reportImmediately;

public:
	bool isReportingImmediately() const;
	void toggleImmediateReports();
};
