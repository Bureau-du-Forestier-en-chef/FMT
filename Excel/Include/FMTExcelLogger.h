#ifndef FMT_EXCEL_WRAPPER_EXCEL_LOGGER_H_INCLUDED
#define FMT_EXCEL_WRAPPER_EXCEL_LOGGER_H_INCLUDED

#include <vector>
#include <string>
#include <memory>
#include <unordered_map>
#include "FMTObject.h"
#include "FMTLogger.h"


namespace Logging
{
	class FMTExcelLogger : public Logging::FMTLogger
	{
	public:
		FMTExcelLogger();
		std::string getPrintOut() const;
		void clearOut();
	#ifdef FMT_WITH_OSI
		virtual FMTLogger* clone() const;
	#endif
	virtual std::unique_ptr <FMTLogger> Clone() const;
	protected:
		void _cout(const char* message) const override;
	private:
		mutable std::string printout;
	};

}
#endif