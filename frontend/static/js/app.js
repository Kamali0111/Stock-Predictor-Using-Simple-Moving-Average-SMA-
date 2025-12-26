async function predict(){
  const symbol=document.getElementById("symbol").value;
  const period=document.getElementById("period").value;

  const res=await fetch("/predict",{
    method:"POST",
    headers:{"Content-Type":"application/json"},
    body:JSON.stringify({symbol,period})
  });

  const d=await res.json();
  document.getElementById("output").innerHTML =
    `Trend: ${d.trend}<br>
     Price: ${d.price.toFixed(2)}<br>
     SMA: ${d.sma.toFixed(2)}<br>
     Confidence: ${d.confidence.toFixed(2)}%`;
}