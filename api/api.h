#ifndef API_H
#define API_H

#define dh_api_i [[gnu::nonnull(1)]]

#define dh_api_g [[gnu::warn_unused_result]]

#define dh_api_f [[gnu::nonnull(1, 2, 3)]]

#define dh_api_e [[gnu::nonnull(2)]]

#define dh_api_d [[gnu::nonnull(1, 2)]]

#define dh_api_c [[gnu::nonnull(1, 2, 3), gnu::warn_unused_result]]

#define dh_api_b [[gnu::nonnull(1, 3), gnu::warn_unused_result]] 

#define dh_api_a [[gnu::nonnull(1), gnu::warn_unused_result]] 

#endif