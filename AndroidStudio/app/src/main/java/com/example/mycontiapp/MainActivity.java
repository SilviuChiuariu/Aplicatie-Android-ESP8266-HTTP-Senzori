package com.example.mycontiapp;

import android.content.Context;
import android.net.ConnectivityManager;
import android.net.Network;
import android.net.NetworkCapabilities;
import android.net.NetworkRequest;
import android.os.Bundle;
import android.util.Log;
import android.widget.TextView;
import okhttp3.OkHttpClient;
import okhttp3.Request;
import okhttp3.Response;
import androidx.appcompat.app.ActionBarDrawerToggle;
import androidx.appcompat.app.AppCompatActivity;
import androidx.appcompat.widget.Toolbar;
import androidx.drawerlayout.widget.DrawerLayout;
import androidx.fragment.app.Fragment;
import com.google.android.material.navigation.NavigationView;
import java.io.IOException;


public class MainActivity extends AppCompatActivity {
    private OkHttpClient client = new OkHttpClient();
    private DrawerLayout drawerLayout;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        //--ignora daca wifi-ul are internet sau nu, realizand conectarea intre dispozitiv si ruta nou creata
        ConnectivityManager connManager = (ConnectivityManager) getSystemService(Context.CONNECTIVITY_SERVICE);
        NetworkRequest.Builder builder = new NetworkRequest.Builder();
        builder.addTransportType(NetworkCapabilities.TRANSPORT_WIFI);
        builder.addCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET);
        NetworkRequest request = builder.build();
        connManager.requestNetwork(request, new ConnectivityManager.NetworkCallback() {
            @Override
            public void onAvailable(Network network) {
                // Leaga aplicația la rețeaua ESP chiar dacă nu are internet
                connManager.bindProcessToNetwork(network);
            }
        });
        //-------------------------------------------------------------------------------

        Toolbar toolbar = findViewById(R.id.toolbar);
        setSupportActionBar(toolbar);

        drawerLayout = findViewById(R.id.drawer_layout);
        NavigationView navigationView = findViewById(R.id.nav_view);
        ActionBarDrawerToggle toggle = new ActionBarDrawerToggle(
                this, drawerLayout, toolbar,
                R.string.navigation_drawer_open, R.string.navigation_drawer_close);
        drawerLayout.addDrawerListener(toggle);
        toggle.syncState();

        navigationView.setNavigationItemSelectedListener(item -> {
            Fragment selectedFragment = null;
            int id = item.getItemId();

            if (id == R.id.nav_sensor_led) {
                selectedFragment = new FragmentLed();
            } else if (id == R.id.nav_sensor_ledRGB) {
                selectedFragment = new FragmentLedRGB();
            } else if (id == R.id.nav_sensor_matrice) {
                selectedFragment = new FragmentMatrice();
            } else if (id == R.id.nav_sensor_temp) {
                selectedFragment = new FragmentTemperatura();
            }

            if (selectedFragment != null) {
                getSupportFragmentManager().beginTransaction()
                        .replace(R.id.content_frame, selectedFragment)
                        .commit();
            }

            drawerLayout.closeDrawers();
            return true;
        });

        // Fragment implicit la pornire
        if (savedInstanceState == null) {
            getSupportFragmentManager().beginTransaction()
                    .replace(R.id.content_frame, new FragmentLed())
                    .commit();
            navigationView.setCheckedItem(R.id.nav_sensor_led);
        }
    }

    public void sendCommand(String cmd, TextView txtRES22){
        new Thread(new Runnable() {
            @Override
            public void run() {
                String command = "http://192.168.4.1/" + cmd;
                Log.d("Command---------------------------", command);


                Request request = new Request.Builder().url(command).build();

                try{
                    Response response = client.newCall(request).execute();
                    String myResponse = response.body().string();
                    final String cleanResponse = myResponse.replaceAll("\\<.*?\\>","");  //remove html tags
                    cleanResponse.replace("\n","");   //remove all new line characters
                    cleanResponse.replace("\r","");   //remove all carriage characters
                    cleanResponse.replace(" ","");    //remove all space characters
                    cleanResponse.replace("\t","");   //remove all tab characters
                    cleanResponse.trim();
                    Log.d("Response = ", cleanResponse);
                    runOnUiThread(new Runnable() {
                        @Override
                        public void run() { txtRES22.setText(cleanResponse);}
                    });
                }catch (IOException e){
                    e.printStackTrace();
                }
            }
        }).start();
    }
}
