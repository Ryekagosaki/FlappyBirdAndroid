package com.example.flappycpp;

import android.app.Activity;
import android.content.Context;
import android.content.SharedPreferences;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.graphics.Color;
import android.util.Log;
import android.view.MotionEvent;
import android.view.Gravity;
import android.view.View;
import android.view.Window;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.FrameLayout;
import android.widget.LinearLayout;

public final class MainActivity extends Activity {
    private GameView gameView;
    private FrameLayout root;
    private LinearLayout menuPanel;
    private SharedPreferences prefs;
    private int selectedSkin;

    static {
        System.loadLibrary("flappycpp");
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        requestWindowFeature(Window.FEATURE_NO_TITLE);
        getWindow().setFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN,
                WindowManager.LayoutParams.FLAG_FULLSCREEN);
        prefs = getSharedPreferences("flappy_cpp", Context.MODE_PRIVATE);
        nativeSetHighScore(prefs.getInt("high_score", 0));
        selectedSkin = prefs.getInt("selected_skin", 0);
        gameView = new GameView(this);
        gameView.setSkin(selectedSkin);
        root = new FrameLayout(this);
        root.addView(gameView, new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.MATCH_PARENT,
                FrameLayout.LayoutParams.MATCH_PARENT));
        buildMenu();
        setContentView(root);
        root.post(() -> {
            menuPanel.bringToFront();
            menuPanel.setElevation(dp(12));
            menuPanel.setVisibility(View.VISIBLE);
            Log.i("FlappyCpp", "Menu overlay visible, root children=" + root.getChildCount());
        });
    }

    @Override
    protected void onPause() {
        super.onPause();
        nativeOnPause();
        gameView.onPause();
    }

    @Override
    protected void onResume() {
        super.onResume();
        gameView.onResume();
        nativeOnResume();
    }

    public void saveHighScoreFromNative(int score) {
        prefs.edit().putInt("high_score", score).apply();
    }

    private native void nativeSetHighScore(int score);
    private static native void nativeOnPause();
    private static native void nativeOnResume();

    private void buildMenu() {
        menuPanel = new LinearLayout(this);
        menuPanel.setOrientation(LinearLayout.VERTICAL);
        menuPanel.setGravity(Gravity.CENTER);
        menuPanel.setPadding(dp(24), dp(24), dp(24), dp(24));
        menuPanel.setBackgroundColor(Color.argb(120, 8, 18, 28));
        menuPanel.setClickable(true);

        Button play = menuButton("PLAY GAME");
        play.setOnClickListener(v -> {
            menuPanel.setVisibility(View.GONE);
            gameView.startGame(false);
        });
        menuPanel.addView(play, rowParams());

        Button ranked = menuButton("RANKED MODE");
        ranked.setOnClickListener(v -> {
            menuPanel.setVisibility(View.GONE);
            gameView.startGame(true);
        });
        menuPanel.addView(ranked, rowParams());

        FrameLayout.LayoutParams params = new FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.MATCH_PARENT,
                FrameLayout.LayoutParams.MATCH_PARENT);
        root.addView(menuPanel, params);
    }

    private Button menuButton(String label) {
        Button button = new Button(this);
        button.setText(label);
        button.setTextSize(16);
        button.setTextColor(Color.rgb(20, 32, 38));
        button.setAllCaps(false);
        return button;
    }

    private LinearLayout.LayoutParams rowParams() {
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT,
                LinearLayout.LayoutParams.WRAP_CONTENT);
        params.setMargins(0, dp(8), 0, dp(8));
        return params;
    }

    private int dp(int value) {
        return Math.round(value * getResources().getDisplayMetrics().density);
    }

    private final class GameView extends GLSurfaceView {
        private final NativeRenderer renderer = new NativeRenderer();

        GameView(Context context) {
            super(context);
            setEGLContextClientVersion(3);
            setPreserveEGLContextOnPause(true);
            setRenderer(renderer);
            setRenderMode(GLSurfaceView.RENDERMODE_CONTINUOUSLY);
            setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
        }

        @Override
        public boolean onTouchEvent(MotionEvent event) {
            if (event.getActionMasked() == MotionEvent.ACTION_DOWN) {
                queueEvent(() -> NativeRenderer.nativeTouch());
                return true;
            }
            return true;
        }

        void startGame(boolean ranked) {
            queueEvent(() -> NativeRenderer.nativeStartGame(ranked));
        }

        void setSkin(int skin) {
            queueEvent(() -> NativeRenderer.nativeSetSkin(skin));
        }
    }
}
