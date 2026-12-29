#ifdef FMT_WITH_ONNX_RUNTIME
#include "FMTYieldModelNn.h"
#include <boost/serialization/serialization.hpp>
#include <boost/serialization/nvp.hpp>
#include <boost/serialization/export.hpp>

#ifndef FMT_YIELD_MODEL_POOLS_H_INCLUDED
#define FMT_YIELD_MODEL_POOLS_H_INCLUDED

namespace Core
{
	// DocString: FMTYieldModelPools
	/**
	@brief Machine learning yield model predicting carbon pools.
	*/
	class FMTYieldModelPools : public FMTYieldModelNn
	{
	public:
		// DocString: FMTYieldModelPools::FMTYieldModelPools()
		/**
		@brief Default constructor for FMTYieldModelPools.
		*/
		FMTYieldModelPools() = default;
		// DocString: FMTYieldModelPools::FMTYieldModelPools(const FMTYieldModelPools& rhs)
		/**
		@brief Copy constructor for FMTYieldModelPools.
		@param[in] rhs the FMTYieldModelPools to copy.
		*/
		FMTYieldModelPools(const FMTYieldModelPools& rhs)=default;
		// DocString: FMTYieldModelPools:: operator = (const FMTYieldModelPools& rhs)
		/**
		@brief Copy assignment operator for FMTYieldModelPools.
		@param[in] rhs the FMTYieldModelPools to copy.
		@return a reference to this FMTYieldModelPools.
		*/
		FMTYieldModelPools& operator = (const FMTYieldModelPools& rhs) = default;
		// DocString: FMTYieldModelPools::~FMTYieldModelPools()
		/**
		@brief Default destructor for FMTYieldModelPools.
		*/
		~FMTYieldModelPools() override=default;
		// DocString: FMTYieldModelPools::FMTYieldModelPools(const boost::property_tree::ptree& jsonProps, std::vector<std::string>& inputYields)
		/**
		@brief Construct a FMTYieldModelPools from a JSON tree and an input yield name list.
		@param[in] jsonProps the JSON properties.
		@param[in,out] inputYields the input yield names.
		*/
		FMTYieldModelPools(const boost::property_tree::ptree & jsonProps,std::vector<std::string>& inputYields);
		// DocString: FMTYieldModelPools::clone()
		/**
		@brief clone the yield model.
		@return a unique pointer to the cloned yield model.
		*/
		std::unique_ptr<FMTYieldModel>clone() const override;
		// DocString: FMTYieldModelPools::getInputValues()
		/**
		@brief Return the input values for a predictor.
		@param[in] predictor the predictor.
		@return the input values.
		*/
		const std::vector<double> getInputValues(const Graph::FMTPredictor& predictor) const override;
		// DocString: FMTYieldModelPools::getModelType()
		/**
		@brief Return the model type of the yield model.
		@return the model type.
		*/
		static std::string getModelType();
	private:
		template<class Archive>
		void serialize(Archive& ar, const unsigned int version)
		{
			ar& boost::serialization::make_nvp("FMTYieldModelNn",
				boost::serialization::base_object<FMTYieldModelNn>(*this));
		}
	};
}
BOOST_CLASS_EXPORT_KEY(Core::FMTYieldModelPools)
#endif
#endif