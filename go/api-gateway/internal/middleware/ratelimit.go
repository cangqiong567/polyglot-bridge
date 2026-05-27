package middleware

import "net/http"

// RateLimit is a stub rate-limiting middleware.
// In production, replace with a sliding window or token bucket implementation.
func RateLimit(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		// TODO: implement actual rate limiting
		next.ServeHTTP(w, r)
	})
}
