<?php
session_start();
require 'db.php';

// Reset session if user clicks "End Call / Reset"
if (isset($_POST['reset'])) {
    session_destroy();
    header("Location: index.php");
    exit();
}

$phone = "0712345678"; // Default test phone number
$response = "";

// Start USSD session when dialing *334#
if (!isset($_SESSION['step'])) {
    if (isset($_POST['dial']) && trim($_POST['dial']) === '*334#') {
        $_SESSION['step'] = 'main_menu';
    }
} elseif (isset($_POST['input'])) {
    $input = trim($_POST['input']);
    $step = $_SESSION['step'];

    if ($step === 'main_menu') {
        if ($input === '1') {
            $_SESSION['step'] = 'check_balance_pin';
        } elseif ($input === '2') {
            $_SESSION['step'] = 'buy_airtime_amount';
        } else {
            $response = "END Invalid choice. Try again.";
            session_destroy();
        }
    } elseif ($step === 'check_balance_pin') {
        $stmt = $conn->prepare("SELECT full_name, balance FROM users WHERE phone_number = ? AND pin = ?");
        $stmt->bind_param("ss", $phone, $input);
        $stmt->execute();
        $result = $stmt->get_result();

        if ($row = $result->fetch_assoc()) {
            $response = "END Hello " . $row['full_name'] . ", your balance is KES " . number_format($row['balance'], 2);
        } else {
            $response = "END Wrong PIN entered.";
        }
        session_destroy();
    } elseif ($step === 'buy_airtime_amount') {
        $amount = floatval($input);
        if ($amount > 0) {
            $_SESSION['airtime_amount'] = $amount;
            $_SESSION['step'] = 'buy_airtime_pin';
        } else {
            $response = "END Invalid amount.";
            session_destroy();
        }
    } elseif ($step === 'buy_airtime_pin') {
        $amount = $_SESSION['airtime_amount'];
        $stmt = $conn->prepare("SELECT balance FROM users WHERE phone_number = ? AND pin = ?");
        $stmt->bind_param("ss", $phone, $input);
        $stmt->execute();
        $result = $stmt->get_result();

        if ($row = $result->fetch_assoc()) {
            if ($row['balance'] >= $amount) {
                $new_balance = $row['balance'] - $amount;
                $update = $conn->prepare("UPDATE users SET balance = ? WHERE phone_number = ?");
                $update->bind_param("ds", $new_balance, $phone);
                $update->execute();
                $response = "END You bought KES " . number_format($amount, 2) . " airtime. New balance: KES " . number_format($new_balance, 2);
            } else {
                $response = "END Insufficient funds.";
            }
        } else {
            $response = "END Wrong PIN entered.";
        }
        session_destroy();
    }
}

// Set the screen text based on current step
if (empty($response)) {
    $current_step = $_SESSION['step'] ?? 'dialer';
    if ($current_step === 'main_menu') {
        $response = "CON Welcome to MyService\n1. Check Balance\n2. Buy Airtime";
    } elseif ($current_step === 'check_balance_pin') {
        $response = "CON Enter your 4-digit PIN:";
    } elseif ($current_step === 'buy_airtime_amount') {
        $response = "CON Enter airtime amount (KES):";
    } elseif ($current_step === 'buy_airtime_pin') {
        $response = "CON Enter PIN to confirm KES " . $_SESSION['airtime_amount'] . ":";
    }
}
?>

<!DOCTYPE html>
<html>
<head>
    <title>USSD Simulator</title>
    <style>
        body { font-family: Arial, sans-serif; background: #1e1e2f; color: white; display: flex; justify-content: center; align-items: center; height: 100vh; margin: 0; }
        .phone { background: #2c2c3e; padding: 25px; border-radius: 20px; width: 320px; box-shadow: 0 10px 25px rgba(0,0,0,0.5); }
        .screen { background: #111; color: #00ff88; padding: 15px; border-radius: 10px; min-height: 120px; white-space: pre-line; font-family: monospace; font-size: 15px; margin-bottom: 15px; }
        input[type="text"], input[type="password"] { width: 100%; padding: 10px; margin-bottom: 10px; border-radius: 5px; border: none; box-sizing: border-box; }
        button { width: 48%; padding: 10px; border: none; border-radius: 5px; cursor: pointer; font-weight: bold; }
        .send { background: #00c853; color: white; }
        .cancel { background: #d50000; color: white; float: right; }
    </style>
</head>
<body>
<div class="phone">
    <h3>USSD Simulator</h3>
    <div class="screen">
        <?php echo !empty($response) ? htmlspecialchars($response) : "Dial *334# to start...\n(Test PIN: 1234)"; ?>
    </div>
    <form method="POST">
        <?php if (!isset($_SESSION['step']) && empty($response)): ?>
            <input type="text" name="dial" placeholder="Enter *334#" required autofocus>
            <button type="submit" class="send">Dial</button>
        <?php elseif (empty($response) || str_starts_with($response, 'CON')): ?>
            <input type="text" name="input" placeholder="Reply here..." required autofocus>
            <button type="submit" class="send">Send</button>
        <?php endif; ?>
        <button type="submit" name="reset" class="cancel">Cancel / Reset</button>
    </form>
</div>
</body>
</html>
