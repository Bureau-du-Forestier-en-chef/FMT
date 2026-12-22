#include "stdafx.h"
#include <string>

#include <msclr/marshal_cppstd.h>

#include "FMTForm.h"
#include "Controller.h"
#include "Conversions.h"

namespace Wrapper
{
	System::String^ FMTForm::getChangeLog()
	{
		return Conversions::fromUtf8(FMTWrapper::Backend::Controller::getChangeLog());
	}

	System::String^ FMTForm::getExceptionDescription(int p_exceptionId)
	{
		return Conversions::fromUtf8(
			FMTWrapper::Backend::Controller::getExceptionDescription(p_exceptionId));
	}

	void FMTForm::_raiseFromCatch(
		std::string text,
		const std::string& method,
		const int& line,
		const std::string& fil)
	{
		// The Core publishes the stack as an ErrorEvent, which reaches the interface
		// through _toErrorFeedback.
		const std::string errorstack =
			FMTWrapper::Backend::Controller::logCurrentException(
				text,
				method,
				line,
				fil);

		FMTWrapper::Backend::Controller::openErrorLocation(errorstack);
	}

	void FMTForm::_toErrorFeedback(
		const char* p_errorStack)
	{
		FeedBack(
			"*************************************************************",
			gcnew System::EventArgs());

		const std::string message =
			"FMT - ERROR " + std::string(p_errorStack);

		FeedBack(
			gcnew System::String(message.c_str()),
			gcnew System::EventArgs());
	}

	void FMTForm::_toFeedback(
		const char* p_message)
	{
		System::String^ newstr =
			gcnew System::String(p_message);

		System::String^ cleaned =
			newstr->Replace("\n", "");

		cleaned->Trim();

		if (cleaned->Length > 0)
		{
			FeedBack(
				cleaned,
				gcnew System::EventArgs());
		}
	}

	System::Collections::Generic::List<System::String^>^
		FMTForm::ObtenirListeContraintes(
			int indexScenario)
	{
		System::Collections::Generic::List<System::String^>^ retour =
			gcnew System::Collections::Generic::List<System::String^>();

		try
		{
			retour = Conversions::toManagedList(
				FMTWrapper::Backend::Controller::getConstraintsAsText(indexScenario));
		}
		catch (...)
		{
			retour->Clear();

			_raiseFromCatch(
				"",
				"FMTForm::ObtenirListeContraintes",
				__LINE__,
				__FILE__);
		}

		return retour;
	}

	System::Collections::Generic::List<System::String^>^
		FMTForm::ObtenirListeExtentionsSorties()
	{
		System::Collections::Generic::List<System::String^>^ retour =
			gcnew System::Collections::Generic::List<System::String^>();

		try
		{
			retour = Conversions::toManagedList(
				FMTWrapper::Backend::Controller::getVectorDriverExtensions());
		}
		catch (...)
		{
			retour->Clear();

			_raiseFromCatch(
				"",
				"FMTForm::ObtenirListeExtentionsSorties",
				__LINE__,
				__FILE__);
		}

		return retour;
	}

	System::Collections::Generic::List<int>^
		FMTForm::ObtenirListeSolvers()
	{
		System::Collections::Generic::List<int>^ retour =
			gcnew System::Collections::Generic::List<int>();

		try
		{
			for (const int SOLVER : FMTWrapper::Backend::Controller::getAvailableSolvers())
			{
				retour->Add(SOLVER);
			}
		}
		catch (...)
		{
			retour->Clear();

			_raiseFromCatch(
				"",
				"FMTForm::ObtenirListeSolvers",
				__LINE__,
				__FILE__);
		}

		return retour;
	}

	System::String^ FMTForm::ObtenirNomSolveur(int p_solveur)
	{
		System::String^ name;

		try
		{
			name = gcnew System::String(
				FMTWrapper::Backend::Controller::getSolverName(p_solveur).c_str());
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::ObtenirNomSolveur",
				__LINE__,
				__FILE__);
		}

		return name;
	}

	System::Collections::Generic::List<System::String^>^
		FMTForm::ObtenirListeOutputs(
			int indexScenario)
	{
		System::Collections::Generic::List<System::String^>^ retour =
			gcnew System::Collections::Generic::List<System::String^>();

		try
		{
			retour = Conversions::toManagedList(
				FMTWrapper::Backend::Controller::getOutputsNames(indexScenario));
		}
		catch (...)
		{
			retour->Clear();

			_raiseFromCatch(
				"",
				"FMTForm::ObtenirListeOutputs",
				__LINE__,
				__FILE__);
		}

		return retour;
	}

	int FMTForm::ObtenirNombreThemes(
		int indexScenario)
	{
		int retour = 0;

		try
		{
			retour = FMTWrapper::Backend::Controller::getThemesCount(indexScenario);
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::ObtenirNombreThemes",
				__LINE__,
				__FILE__);
		}

		return retour;
	}

	int FMTForm::ObtenirNombrePeriodes(
		System::String^ nomFichierPri,
		int indexScenario)
	{
		int retour = 0;

		try
		{
			retour = FMTWrapper::Backend::Controller::getPeriodsCount(
				Conversions::toStdString(nomFichierPri),
				indexScenario);
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::ObtenirNombrePeriodes",
				__LINE__,
				__FILE__);
		}

		return retour;
	}

	System::Collections::Generic::List<System::String^>^
		FMTForm::getActionsNames(int p_index)
	{
		System::Collections::Generic::List<System::String^>^ actionsNames =
			gcnew System::Collections::Generic::List<System::String^>();

		try
		{
			for (const std::string& NAME :
				FMTWrapper::Backend::Controller::getActionsNames(p_index))
			{
				actionsNames->Add(
					msclr::interop::marshal_as<System::String^>(NAME));
			}
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::getActionsNames",
				__LINE__,
				__FILE__);
		}

		return actionsNames;
	}

	System::Collections::Generic::List<System::String^>^
		FMTForm::getAggregates(int p_modelIndex)
	{
		System::Collections::Generic::List<System::String^>^ aggregatesList =
			gcnew System::Collections::Generic::List<System::String^>();

		try
		{
			aggregatesList = Conversions::toManagedList(
				FMTWrapper::Backend::Controller::getAggregates(p_modelIndex));
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::getAggregates",
				__LINE__,
				__FILE__);
		}

		return aggregatesList;
	}

	System::Collections::Generic::List<System::String^>^
		FMTForm::getYields(int p_index)
	{
		System::Collections::Generic::List<System::String^>^
			yieldsNamesConverted =
			gcnew System::Collections::Generic::List<System::String^>();

		try
		{
			yieldsNamesConverted = Conversions::toManagedList(
				FMTWrapper::Backend::Controller::getYieldsNames(p_index));
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::getYields",
				__LINE__,
				__FILE__);
		}

		return yieldsNamesConverted;
	}

	double FMTForm::getYield(
		int p_modelIndex,
		System::String^ p_mask,
		System::String^ p_yield,
		int p_age)
	{
		double result = 0.0;

		try
		{
			result = FMTWrapper::Backend::Controller::getYield(
				p_modelIndex,
				Conversions::toStdString(p_mask),
				Conversions::toStdString(p_yield),
				p_age);
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::getYield",
				__LINE__,
				__FILE__);
		}

		return result;
	}

	double FMTForm::getMaxAge(int p_modelIndex)
	{
		double result = 0.0;

		try
		{
			result = static_cast<double>(
				FMTWrapper::Backend::Controller::getMaxAge(p_modelIndex));
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::getMaxAge",
				__LINE__,
				__FILE__);
		}

		return result;
	}

	bool FMTForm::validateMask(
		const int p_modelIndex,
		System::String^ p_mask)
	{
		bool result = false;

		try
		{
			result = FMTWrapper::Backend::Controller::validateMask(
				p_modelIndex,
				Conversions::toStdString(p_mask));
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::validateMask",
				__LINE__,
				__FILE__);
		}

		return result;
	}

	System::Collections::Generic::List<System::String^>^
		FMTForm::getAllMasks(
			int p_modelIndex,
			const int p_periods,
			System::Collections::Generic::List<int>^ p_themesNumbers,
			System::String^ p_cheminRasters)
	{
		System::Collections::Generic::List<System::String^>^ result =
			gcnew System::Collections::Generic::List<System::String^>();

		try
		{
			std::vector<int> themes;

			for each (int theme in p_themesNumbers)
			{
				themes.push_back(theme);
			}

			for (const std::string& MASK :
				FMTWrapper::Backend::Controller::getAllMasks(
					p_modelIndex,
					p_periods,
					themes,
					Conversions::toStdString(p_cheminRasters)))
			{
				result->Add(gcnew System::String(MASK.c_str()));
			}
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::getAllMasks",
				__LINE__,
				__FILE__);
		}

		return result;
	}

	bool FMTForm::writetoprojectfromcache(
		System::String^ p_destinationDirectory)
	{
		bool passed = true;

		try
		{
			FMTWrapper::Backend::Controller::writeScenariosToProject(
				Conversions::toStdString(p_destinationDirectory));
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::writetoprojectfromcache",
				__LINE__,
				__FILE__);

			passed = false;
		}

		return passed;
	}


	void FMTForm::SetModelParameter(int p_modelIndex, IntegerModelParameter p_parameter, int p_value)
	{
		try { FMTWrapper::Backend::Controller::setModelParameter(p_modelIndex,
			static_cast<FMTWrapper::Backend::IntegerModelParameter>(static_cast<int>(p_parameter)), p_value); }
		catch (...) { _raiseFromCatch("", "FMTForm::SetModelParameter(Integer)", __LINE__, __FILE__); }
	}

	void FMTForm::SetModelParameter(int p_modelIndex, RealModelParameter p_parameter, double p_value)
	{
		try { FMTWrapper::Backend::Controller::setModelParameter(p_modelIndex,
			static_cast<FMTWrapper::Backend::RealModelParameter>(static_cast<int>(p_parameter)), p_value); }
		catch (...) { _raiseFromCatch("", "FMTForm::SetModelParameter(Real)", __LINE__, __FILE__); }
	}

	void FMTForm::SetModelParameter(int p_modelIndex, BooleanModelParameter p_parameter, bool p_value)
	{
		try { FMTWrapper::Backend::Controller::setModelParameter(p_modelIndex,
			static_cast<FMTWrapper::Backend::BooleanModelParameter>(static_cast<int>(p_parameter)), p_value); }
		catch (...) { _raiseFromCatch("", "FMTForm::SetModelParameter(Boolean)", __LINE__, __FILE__); }
	}

	void FMTForm::SetModelParameter(int p_modelIndex, TextModelParameter p_parameter, System::String^ p_value)
	{
		try { FMTWrapper::Backend::Controller::setModelParameter(p_modelIndex,
			static_cast<FMTWrapper::Backend::TextModelParameter>(static_cast<int>(p_parameter)),
			Conversions::toStdString(p_value)); }
		catch (...) { _raiseFromCatch("", "FMTForm::SetModelParameter(Text)", __LINE__, __FILE__); }
	}

	int FMTForm::GetModelParameter(int p_modelIndex, IntegerModelParameter p_parameter)
	{
		try { return FMTWrapper::Backend::Controller::getModelParameter(p_modelIndex,
			static_cast<FMTWrapper::Backend::IntegerModelParameter>(static_cast<int>(p_parameter))); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameter(Integer)", __LINE__, __FILE__); }
		return 0;
	}

	double FMTForm::GetModelParameter(int p_modelIndex, RealModelParameter p_parameter)
	{
		try { return FMTWrapper::Backend::Controller::getModelParameter(p_modelIndex,
			static_cast<FMTWrapper::Backend::RealModelParameter>(static_cast<int>(p_parameter))); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameter(Real)", __LINE__, __FILE__); }
		return 0.0;
	}

	bool FMTForm::GetModelParameter(int p_modelIndex, BooleanModelParameter p_parameter)
	{
		try { return FMTWrapper::Backend::Controller::getModelParameter(p_modelIndex,
			static_cast<FMTWrapper::Backend::BooleanModelParameter>(static_cast<int>(p_parameter))); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameter(Boolean)", __LINE__, __FILE__); }
		return false;
	}

	System::String^ FMTForm::GetModelParameter(int p_modelIndex, TextModelParameter p_parameter)
	{
		try { return Conversions::fromUtf8(FMTWrapper::Backend::Controller::getModelParameter(p_modelIndex,
			static_cast<FMTWrapper::Backend::TextModelParameter>(static_cast<int>(p_parameter)))); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameter(Text)", __LINE__, __FILE__); }
		return System::String::Empty;
	}

	System::String^ FMTForm::GetModelParameterName(IntegerModelParameter p_parameter)
	{
		try { return Conversions::fromUtf8(FMTWrapper::Backend::Controller::getModelParameterName(
			static_cast<FMTWrapper::Backend::IntegerModelParameter>(static_cast<int>(p_parameter)))); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameterName(Integer)", __LINE__, __FILE__); }
		return System::String::Empty;
	}
	System::String^ FMTForm::GetModelParameterName(RealModelParameter p_parameter)
	{
		try { return Conversions::fromUtf8(FMTWrapper::Backend::Controller::getModelParameterName(
			static_cast<FMTWrapper::Backend::RealModelParameter>(static_cast<int>(p_parameter)))); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameterName(Real)", __LINE__, __FILE__); }
		return System::String::Empty;
	}
	System::String^ FMTForm::GetModelParameterName(BooleanModelParameter p_parameter)
	{
		try { return Conversions::fromUtf8(FMTWrapper::Backend::Controller::getModelParameterName(
			static_cast<FMTWrapper::Backend::BooleanModelParameter>(static_cast<int>(p_parameter)))); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameterName(Boolean)", __LINE__, __FILE__); }
		return System::String::Empty;
	}
	System::String^ FMTForm::GetModelParameterName(TextModelParameter p_parameter)
	{
		try { return Conversions::fromUtf8(FMTWrapper::Backend::Controller::getModelParameterName(
			static_cast<FMTWrapper::Backend::TextModelParameter>(static_cast<int>(p_parameter)))); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameterName(Text)", __LINE__, __FILE__); }
		return System::String::Empty;
	}

	System::String^ FMTForm::GetModelParameterDescription(IntegerModelParameter p_parameter, bool p_french)
	{
		try { return Conversions::fromUtf8(FMTWrapper::Backend::Controller::getModelParameterDescription(
			static_cast<FMTWrapper::Backend::IntegerModelParameter>(static_cast<int>(p_parameter)), p_french)); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameterDescription(Integer)", __LINE__, __FILE__); }
		return System::String::Empty;
	}
	System::String^ FMTForm::GetModelParameterDescription(RealModelParameter p_parameter, bool p_french)
	{
		try { return Conversions::fromUtf8(FMTWrapper::Backend::Controller::getModelParameterDescription(
			static_cast<FMTWrapper::Backend::RealModelParameter>(static_cast<int>(p_parameter)), p_french)); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameterDescription(Real)", __LINE__, __FILE__); }
		return System::String::Empty;
	}
	System::String^ FMTForm::GetModelParameterDescription(BooleanModelParameter p_parameter, bool p_french)
	{
		try { return Conversions::fromUtf8(FMTWrapper::Backend::Controller::getModelParameterDescription(
			static_cast<FMTWrapper::Backend::BooleanModelParameter>(static_cast<int>(p_parameter)), p_french)); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameterDescription(Boolean)", __LINE__, __FILE__); }
		return System::String::Empty;
	}
	System::String^ FMTForm::GetModelParameterDescription(TextModelParameter p_parameter, bool p_french)
	{
		try { return Conversions::fromUtf8(FMTWrapper::Backend::Controller::getModelParameterDescription(
			static_cast<FMTWrapper::Backend::TextModelParameter>(static_cast<int>(p_parameter)), p_french)); }
		catch (...) { _raiseFromCatch("", "FMTForm::GetModelParameterDescription(Text)", __LINE__, __FILE__); }
		return System::String::Empty;
	}

	void FMTForm::CloseLogger()
	{
		try
		{
			FMTWrapper::Backend::Controller::closeLogger();
		}
		catch (...)
		{
			_raiseFromCatch(
				"",
				"FMTForm::CloseLogger",
				__LINE__,
				__FILE__);
		}
	}
}
