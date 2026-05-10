#ifndef IFILTER_H
#define IFILTER_H

/**
 * @file IFilter.h
 * @brief Interface for all filter operations in the project.
 *
 * Provides the ability to set parameters, apply the filter, and revert
 * parameters back to their default settings for classes implementing filter
 * functionality.
 */

class IPPM_Image;
class Param;

/**
 * @class IFilter
 * @brief Interface for filter classes.
 *
 * This interface defines methods for setting parameters, applying a filter to
 * an image, and reverting parameters to default values. All filters should
 * implement this interface.
 */
class IFilter {
public:
  /**
   * @brief Sets the parameters for the filter.
   *
   * @param param Pointer to a Param object containing the settings for the
   * filter.
   */
  virtual void setParameter(Param *param) = 0;

  /**
   * @brief Applies the filter to a given image.
   *
   * @param image Pointer to an IPPM_Image object representing the image to
   * which the filter will be applied.
   */
  virtual void apply(IPPM_Image *image) = 0;

  /**
   * @brief Reverts the filter parameters to their default settings.
   *
   * This method allows for resetting the filter state, effectively "undoing"
   * any parameter changes applied since instantiation.
   */
  virtual void revert() = 0;

  virtual ~IFilter() {}
};

#endif // IFILTER_H
