from flask import Flask, render_template, request, redirect, url_for, session, flash
import os

app = Flask(__name__)
app.secret_key = os.urandom(24)  # 用于session的密钥


# 首页路由
@app.route('/dashboard')
def index():
    return render_template('index.html')


# 登录页面路由
@app.route('/login', methods=['GET', 'POST'])
def login():
    if request.method == 'POST':
        username = request.form.get('username')
        password = request.form.get('password')

        # 这里可以添加实际的验证逻辑
        if username and password:
            session['username'] = username
            flash('登录成功！', 'success')
            return redirect(url_for('index'))
        else:
            flash('请输入用户名和密码', 'error')

    return render_template('login.html')


# 注册页面路由
@app.route('/register', methods=['GET', 'POST'])
def register():
    if request.method == 'POST':
        username = request.form.get('username')
        password = request.form.get('password')
        confirm_password = request.form.get('confirm_password')

        # 简单的验证逻辑
        if not username or not password:
            flash('用户名和密码不能为空', 'error')
        elif password != confirm_password:
            flash('两次输入的密码不一致', 'error')
        else:
            # 这里可以添加实际的用户注册逻辑（如保存到数据库）
            flash('注册成功！请登录', 'success')
            return redirect(url_for('login'))

    return render_template('register.html')


# 注销路由
@app.route('/logout')
def logout():
    session.pop('username', None)
    flash('已成功注销', 'success')
    return redirect(url_for('index'))


if __name__ == '__main__':
    # 在80端口运行，需要管理员权限或使用sudo
    # 注意：在Linux/Mac上，1024以下端口需要root权限
    app.run(host='0.0.0.0', port=80, debug=True)