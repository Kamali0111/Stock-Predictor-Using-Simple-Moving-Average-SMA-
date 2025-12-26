from flask import Flask, request, jsonify, render_template
import yfinance as yf
import subprocess, json

app = Flask(__name__, template_folder="../frontend/templates", static_folder="../frontend/static")

@app.route('/')
def index():
    return render_template('index.html')

@app.route('/predict', methods=['POST'])
def predict():
    data = request.json
    symbol = data['symbol']
    period = int(data['period'])

    stock = yf.Ticker(symbol)
    hist = stock.history(period="1y")
    prices = hist['Close'].tolist()

    payload = json.dumps({"prices": prices, "period": period})

    result = subprocess.run(
        ["./cpp_engine/sma_engine"],
        input=payload,
        text=True,
        capture_output=True
    )

    return jsonify(json.loads(result.stdout))

if __name__ == "__main__":
    app.run(debug=True)