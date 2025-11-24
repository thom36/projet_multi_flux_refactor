using System;
using System.IO;
using System.Text.Json;
using System.Text.Json.Serialization;
using ParameterInfo.MarketDescription;
using ParameterInfo.RebalancingOracleDescriptions;
using ParameterInfo.MathModelDescriptions;
using MarketDataGeneration;
using ParameterInfo.JsonUtils;
using ParameterInfo;

namespace Reader
{
    public class  jsonReader : IDataReader<TestParameters>
    {
        public TestParameters LoadData(string jsonFilePath)
        {
            string jsonString = File.ReadAllText(jsonFilePath);
            return ParameterInfo.JsonUtils.JsonIO.FromJson(jsonString);
        }
    }
}

