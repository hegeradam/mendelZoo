#include "DiagnosticsSettings.h"

bool DiagnosticsSettings::s_reportImmediately = false;

bool DiagnosticsSettings::isReportingImmediately() const {
	return s_reportImmediately;
}

void DiagnosticsSettings::toggleImmediateReports() {
	s_reportImmediately = not s_reportImmediately;
}
