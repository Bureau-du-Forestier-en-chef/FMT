
#include "FMTYieldModel.h"
#include <vector>
#include <string>
#include <memory>
#include <boost/thread/recursive_mutex.hpp>
#include <boost/serialization/serialization.hpp>
#include <boost/serialization/nvp.hpp>
#include <boost/serialization/export.hpp>

#ifndef FMT_FMT_YIELD_MODEL_TSLA_H_INCLUDED
#define FMT_FMT_YIELD_MODEL_TSLA_H_INCLUDED

namespace Core
{
	class FMTTheme;
	// DocString: FMTYieldModelTsla
	/**
	@brief Yield model returning the time since last disturbance, always added by default by the yield parser.
	*/
	class FMT_EXPORT FMTYieldModelTsla : public FMTYieldModel
	{
	
	public:
		// DocString: FMTYieldModelTsla::FMTYieldModelTsla()
		/**
		@brief Default constructor for FMTYieldModelTsla.
		*/
		FMTYieldModelTsla();
		// DocString: FMTYieldModelTsla::FMTYieldModelTsla(const FMTYieldModelTsla& rhs)
		/**
		@brief Copy constructor for FMTYieldModelTsla.
		@param[in] rhs the FMTYieldModelTsla to copy.
		*/
		FMTYieldModelTsla(const FMTYieldModelTsla& rhs)=default;
		// DocString: FMTYieldModelTsla::operator = (const FMTYieldModelTsla& rhs)
		/**
		@brief Copy assignment operator for FMTYieldModelTsla.
		@param[in] rhs the FMTYieldModelTsla to copy.
		@return a reference to this FMTYieldModelTsla.
		*/
		FMTYieldModelTsla& operator = (const FMTYieldModelTsla& rhs)=default;
		// DocString: FMTYieldModelTsla::~FMTYieldModelTsla()
		/**
		@brief Default destructor for FMTYieldModelTsla.
		*/
		~FMTYieldModelTsla() override=default;
		// DocString: FMTYieldModelTsla::clone()
		/**
		@brief clone the yield model.
		@return a unique pointer to the cloned yield model.
		*/
		std::unique_ptr<FMTYieldModel>clone() const override;
		// DocString: FMTYieldModelTsla::predict
		/**
		@brief Predict the time since last action for a request.
		@param[in] request the yield request.
		@return the predicted values.
		*/
		const std::vector<double>predict(const Core::FMTYieldRequest& request) const override;
		// DocString: FMTYieldModelTsla::getModelType()
		/**
		@brief Return the model type of the yield model.
		@return the model type.
		*/
		static std::string getModelType();
		// DocString: FMTYieldModelTsla::preSolve
		/**
		@brief Return a presolved copy of the yield model.
		@param[in] filter the mask filter.
		@param[in] newthemes the presolved themes.
		@return the presolved yield model.
		*/
		std::unique_ptr<FMTYieldModel> preSolve(const FMTMaskFilter& filter,
			const std::vector<FMTTheme>& newthemes) const override;
		// DocString: FMTYieldModelTsla::postSolve
		/**
		@brief Return a postsolved copy of the yield model, restoring the original output and constraint masks.
		@param[in] filter the mask filter.
		@param[in] basethemes the original themes.
		@return the postsolved yield model.
		*/
		std::unique_ptr<FMTYieldModel> postSolve(const FMTMaskFilter& filter,
			const std::vector<FMTTheme>& basethemes) const override;
		// DocString: FMTyieldmodelTSLAl::std::string()
		/**
		@brief Return the string representation of the yield model.
		@return the string representation.
		*/
		operator std::string() const override;
	private:
		friend class boost::serialization::access;
		template<class Archive>
		void serialize(Archive& ar, const unsigned int version)
		{
			ar& boost::serialization::make_nvp("FMTYieldModel",
				boost::serialization::base_object<FMTYieldModel>(*this));
		}
	};
}
BOOST_CLASS_EXPORT_KEY(Core::FMTYieldModelTsla)
#endif
