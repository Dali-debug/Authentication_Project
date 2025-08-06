#!/bin/bash

echo "=== Portfolio Authentication System Demo ==="
echo "This demonstrates the new portfolio features added to the authentication system"
echo ""

echo "1. Building the application..."
make clean && make

echo ""
echo "2. Running basic authentication tests..."
./auth_app < test_cases.txt

echo ""
echo "3. Running portfolio feature tests..."
./auth_app < portfolio_test_cases.txt

echo ""
echo "4. Checking user data with portfolio information..."
echo "Users file content:"
cat users.txt
echo ""

echo "Demo completed! The system now supports:"
echo "✅ Secure user authentication"
echo "✅ User profile management (name, email, bio)"
echo "✅ Portfolio project management"
echo "✅ Session-based login system"
echo "✅ Professional portfolio display"
echo ""
echo "This makes the authentication project suitable for:"
echo "- Developer portfolios"
echo "- Professional showcases"
echo "- Project management systems"
echo "- Educational purposes"